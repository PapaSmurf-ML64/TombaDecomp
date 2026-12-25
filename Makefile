TARGET   := scus_942.36
BUILD    := build
CROSS    := mips64-linux-gnu-
AS       := $(CROSS)as
LD       := $(CROSS)ld
OBJCOPY  := $(CROSS)objcopy
ASFLAGS  := -EL -mabi=32 -march=r3000 -mtune=r3000 -no-pad-sections -G0 -Iinclude
LDFLAGS  := -EL -m elf32ltsmip --no-check-sections -nostdlib -T $(TARGET).ld \
            -T undefined_funcs_auto.txt -T undefined_syms_auto.txt -T $(BUILD)/bss_syms.txt -T $(BUILD)/scratchpad_syms.txt -Map $(BUILD)/$(TARGET).map

CC1      := tools/gcc/2.7.2/cc1
CFLAGS   := -O2 -G0 -quiet
CPPFLAGS := -P -undef -nostdinc -Iinclude -D_LANGUAGE_C -Dmips -D__GNUC__=2
MASPSX   := python3 tools/maspsx/maspsx.py --aspsx-version=2.56 --expand-div
REORDER  := python3 tools/as_reorder.py
REORDER_C := $(shell grep -v '^[[:space:]]*\(\#\|$$\)' config/reorder_srcs.txt 2>/dev/null)
REORDER_O := $(patsubst %.c,$(BUILD)/%.o,$(REORDER_C))

# asm/nonmatchings/ is pulled in by INCLUDE_ASM, so it is not assembled directly.
S_FILES  := $(shell find -L asm -name '*.s' -not -path 'asm/nonmatchings/*' -not -path 'asm/overlays/*' -not -path 'asm/regions/*')
C_FILES  := $(wildcard src/*.c src/psyq/*/*.c)
O_FILES  := $(patsubst %.s,$(BUILD)/%.o,$(S_FILES)) $(patsubst %.c,$(BUILD)/%.o,$(C_FILES))

all: $(BUILD)/SCUS_942.36
	@sha1sum -c checksum.sha1

$(BUILD)/%.o: %.s
	@mkdir -p $(dir $@)
	$(AS) $(ASFLAGS) -o $@ $<

$(REORDER_O): $(BUILD)/%.o: %.c $(wildcard include/*.h) config/reorder_srcs.txt
	@mkdir -p $(dir $@)
	cpp $(CPPFLAGS) $< | $(CC1) $(CFLAGS) | $(REORDER) | $(AS) $(ASFLAGS) -o $@

$(BUILD)/src/%.o: src/%.c $(wildcard include/*.h)
	@mkdir -p $(dir $@)
	cpp $(CPPFLAGS) $< | $(CC1) $(CFLAGS) | $(MASPSX) | $(AS) $(ASFLAGS) -o $@

# Scratchpad globals (D_1F800xxx) referenced from C are defined automatically.
# Scratchpad globals (D_1F800xxx) referenced from any C file, main or overlay.
ALL_C    := $(C_FILES) $(wildcard src/overlays/*/*.c)
$(BUILD)/scratchpad_syms.txt: $(ALL_C) config/scratchpad_syms.ld
	@mkdir -p $(BUILD)
	@{ cat config/scratchpad_syms.ld; grep -oh 'D_1F80[0-9A-F]\{4\}' $(ALL_C) | sort -u | sed 's/D_\(.*\)/D_\1 = 0x\1;/'; } > $@

$(BUILD)/bss_syms.txt: symbol_addrs.txt config/main_ovl_syms.txt
	@mkdir -p $(BUILD)
	@grep -h 'absolute:True' symbol_addrs.txt config/main_ovl_syms.txt | sed 's/[[:space:]]*\/\/.*//' > $@

$(BUILD)/$(TARGET).elf: $(O_FILES) $(TARGET).ld $(BUILD)/bss_syms.txt $(BUILD)/scratchpad_syms.txt
	$(LD) $(LDFLAGS) -o $@

$(BUILD)/SCUS_942.36: $(BUILD)/$(TARGET).elf
	$(OBJCOPY) -O binary $< $@

split:
	.venv/bin/python -m splat split $(TARGET).yaml

clean:
	rm -rf $(BUILD)

.PHONY: all split clean

# ---- Overlays (overlays/<name>.yaml, one byte-matching target each) ----
OVERLAYS := $(patsubst overlays/%.yaml,%,$(wildcard overlays/*.yaml))
OVL_LDFLAGS = -EL -m elf32ltsmip --no-check-sections -nostdlib -T $(BUILD)/main_syms.ld -T $(BUILD)/scratchpad_syms.txt

# Main-executable symbols for overlays, minus the shared overlay load area
# (0x800E7388-0x801FFFFF), which each overlay defines for itself.
$(BUILD)/main_syms.ld: $(BUILD)/$(TARGET).elf
	$(CROSS)nm $< | awk '$$2 ~ /^[TtDdBbRrAa]$$/ { a = strtonum("0x" $$1); \
	  if ((a < 0x800E7388 || a > 0x801FFFFF) && (a < 0x1F800000 || a > 0x1F800FFF)) printf "%s = 0x%s;\n", $$3, $$1 }' | sort -u > $@

define OVERLAY_RULES
$(1)_CALLBACKS := $(if $(filter x%,$(1)),overlays/area_callbacks.ld)
$(1)_S := $$(shell find -L asm/overlays/$(1) -name '*.s' -not -path '*/nonmatchings/*' 2>/dev/null)
$(1)_C := $$(wildcard src/overlays/$(1)/*.c)
$(1)_O := $$(patsubst %.s,$(BUILD)/%.o,$$($(1)_S)) $$(patsubst %.c,$(BUILD)/%.o,$$($(1)_C))

$(BUILD)/overlays/$(1).elf: $$($(1)_O) overlays/$(1).ld $$($(1)_CALLBACKS) $(BUILD)/main_syms.ld $(BUILD)/scratchpad_syms.txt
	@mkdir -p $(BUILD)/overlays
	$(LD) $(OVL_LDFLAGS) $$(addprefix -T ,$$($(1)_CALLBACKS)) -T overlays/$(1).ld -T overlays/$(1)_undefined_funcs_auto.txt \
	      -T overlays/$(1)_undefined_syms_auto.txt -Map $(BUILD)/overlays/$(1).map -o $$@

$(BUILD)/overlays/$(1).bin: $(BUILD)/overlays/$(1).elf
	$(OBJCOPY) -O binary $$< $$@
endef
$(foreach o,$(OVERLAYS),$(eval $(call OVERLAY_RULES,$(o))))

# INCLUDE_ASM is expanded by the assembler. Recompile its C object when a
# fresh split changes a routine or moves a switch table into it.
define ASM_DEPS
$(BUILD)/$(1:.c=.o): $(wildcard $(2)/nonmatchings/$(basename $(notdir $(1)))/*.s)
endef
$(foreach c,$(C_FILES),$(eval $(call ASM_DEPS,$(c),asm)))
$(foreach o,$(OVERLAYS),$(foreach c,$(filter-out %_common.c,$($(o)_C)),\
    $(eval $(call ASM_DEPS,$(c),asm/overlays/$(o)))))

# Area wrappers include x00's C source, which uses x00's assembly paths.
define COMMON_DEPS
$(patsubst %.c,$(BUILD)/%.o,$(wildcard src/overlays/x*/x??_$(1).c)): src/overlays/x00/x00_$(1).c $(wildcard asm/overlays/x00/nonmatchings/x00_$(1)/*.s)
endef
$(foreach unit,common effects_common contact_common movement_common,$(eval $(call COMMON_DEPS,$(unit))))

$(BUILD)/src/overlays/%.o: src/overlays/%.c $(wildcard include/*.h)
	@mkdir -p $(dir $@)
	cpp $(CPPFLAGS) $< | $(CC1) $(CFLAGS) | $(MASPSX) | $(AS) $(ASFLAGS) -o $@

overlays: $(foreach o,$(OVERLAYS),$(BUILD)/overlays/$(o).bin)
	@for o in $(OVERLAYS); do \
	  exp=$$(sed -n 's/^sha1: //p' overlays/$$o.yaml); \
	  got=$$(sha1sum $(BUILD)/overlays/$$o.bin | cut -d' ' -f1); \
	  if [ "$$exp" = "$$got" ]; then echo "overlay $$o: OK"; else echo "overlay $$o: FAILED"; fail=1; fi; \
	done; exit $${fail:-0}

.PHONY: overlays

# ---- EU Boot Launchers (SCES_013.30 and SCES_013.31) ----
EU_BOOT_30_DIR := $(BUILD)/regions/eu_boot_30
EU_BOOT_31_DIR := $(BUILD)/regions/eu_boot_31
EU_BOOT_30_S := $(shell find -L asm/regions/eu_boot_30 -name '*.s' -not -path '*/nonmatchings/*' 2>/dev/null)
EU_BOOT_31_S := $(shell find -L asm/regions/eu_boot_31 -name '*.s' -not -path '*/nonmatchings/*' 2>/dev/null)
EU_BOOT_C := $(wildcard src/eu_boot/*.c)

$(EU_BOOT_30_DIR)/%.o: %.s
	@mkdir -p $(dir $@)
	$(AS) $(ASFLAGS) -o $@ $<

$(EU_BOOT_31_DIR)/%.o: %.s
	@mkdir -p $(dir $@)
	$(AS) $(ASFLAGS) -o $@ $<

$(EU_BOOT_30_DIR)/src/eu_boot/%.o: src/eu_boot/%.c $(wildcard include/*.h) $(wildcard asm/regions/eu_boot_30/nonmatchings/eu_boot/*.s)
	@mkdir -p $(dir $@)
	cpp $(CPPFLAGS) -DVERSION_EU_30 $< | $(CC1) $(CFLAGS) | $(MASPSX) | $(AS) $(ASFLAGS) -o $@

$(EU_BOOT_31_DIR)/src/eu_boot/%.o: src/eu_boot/%.c $(wildcard include/*.h) $(wildcard asm/regions/eu_boot_31/nonmatchings/eu_boot/*.s)
	@mkdir -p $(dir $@)
	cpp $(CPPFLAGS) -DVERSION_EU_31 $< | $(CC1) $(CFLAGS) | $(MASPSX) | $(AS) $(ASFLAGS) -o $@

$(EU_BOOT_30_DIR)/sces_013.30.elf: $(patsubst %.s,$(EU_BOOT_30_DIR)/%.o,$(EU_BOOT_30_S)) $(patsubst %.c,$(EU_BOOT_30_DIR)/%.o,$(EU_BOOT_C)) $(EU_BOOT_30_DIR)/sces_013.30.ld
	$(LD) -EL -m elf32ltsmip --no-check-sections -nostdlib -T $(EU_BOOT_30_DIR)/sces_013.30.ld \
	      -T $(EU_BOOT_30_DIR)/undefined_funcs_auto.txt -T $(EU_BOOT_30_DIR)/undefined_syms_auto.txt \
	      -Map $(EU_BOOT_30_DIR)/sces_013.30.map -o $@

$(EU_BOOT_31_DIR)/bss_syms.txt: regions/eu_boot/symbol_addrs_31.txt
	@mkdir -p $(dir $@)
	@grep 'absolute:True' $< | sed 's/ *\/\/.*//' > $@

$(EU_BOOT_31_DIR)/sces_013.31.elf: $(patsubst %.s,$(EU_BOOT_31_DIR)/%.o,$(EU_BOOT_31_S)) $(patsubst %.c,$(EU_BOOT_31_DIR)/%.o,$(EU_BOOT_C)) $(EU_BOOT_31_DIR)/sces_013.31.ld $(EU_BOOT_31_DIR)/bss_syms.txt
	$(LD) -EL -m elf32ltsmip --no-check-sections -nostdlib -T $(EU_BOOT_31_DIR)/sces_013.31.ld \
	      -T $(EU_BOOT_31_DIR)/undefined_funcs_auto.txt -T $(EU_BOOT_31_DIR)/undefined_syms_auto.txt -T $(EU_BOOT_31_DIR)/bss_syms.txt \
	      -Map $(EU_BOOT_31_DIR)/sces_013.31.map -o $@

$(EU_BOOT_30_DIR)/SCES_013.30: $(EU_BOOT_30_DIR)/sces_013.30.elf
	$(OBJCOPY) -O binary $< $@

$(EU_BOOT_31_DIR)/SCES_013.31: $(EU_BOOT_31_DIR)/sces_013.31.elf
	$(OBJCOPY) -O binary $< $@

eu-boot: $(EU_BOOT_30_DIR)/SCES_013.30 $(EU_BOOT_31_DIR)/SCES_013.31
	@for pair in "30:SCES_013.30:regions/eu_boot/sces_013.30.yaml" "31:SCES_013.31:regions/eu_boot/sces_013.31.yaml"; do \
	  n=$${pair%%:*}; rest=$${pair#*:}; bin=$${rest%%:*}; yml=$${rest#*:}; \
	  exp=$$(sed -n 's/^sha1: //p' $$yml); \
	  got=$$(sha1sum $(BUILD)/regions/eu_boot_$$n/$$bin | cut -d' ' -f1); \
	  if [ "$$exp" = "$$got" ]; then echo "eu-boot $$bin: OK"; else echo "eu-boot $$bin: FAILED"; fail=1; fi; \
	done; exit $${fail:-0}

eu-boot-split:
	@mkdir -p $(EU_BOOT_30_DIR) $(EU_BOOT_31_DIR)
	@rm -rf asm/regions/eu_boot_30 asm/regions/eu_boot_31
	@mv src/eu_boot src/eu_boot.keep && \
	  (.venv/bin/python -m splat split regions/eu_boot/sces_013.30.yaml && \
	   .venv/bin/python -m splat split regions/eu_boot/sces_013.31.yaml) ; \
	  rc=$$?; rm -rf src/eu_boot; mv src/eu_boot.keep src/eu_boot; exit $$rc

.PHONY: eu-boot eu-boot-split
