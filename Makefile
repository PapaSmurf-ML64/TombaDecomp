TARGET   := scus_942.36
BUILD    := build
CROSS    := mips64-linux-gnu-
AS       := $(CROSS)as
LD       := $(CROSS)ld
OBJCOPY  := $(CROSS)objcopy
ASFLAGS  := -EL -mabi=32 -march=r3000 -mtune=r3000 -no-pad-sections -G0 -Iinclude
LDFLAGS  := -EL -m elf32ltsmip --no-check-sections -nostdlib -T $(TARGET).ld \
            -T undefined_funcs_auto.txt -T undefined_syms_auto.txt -T $(BUILD)/scratchpad_syms.txt -Map $(BUILD)/$(TARGET).map

CC1      := tools/gcc/2.7.2/cc1
CFLAGS   := -O2 -G0 -quiet
CPPFLAGS := -P -undef -nostdinc -Iinclude -D_LANGUAGE_C -Dmips -D__GNUC__=2
MASPSX   := python3 tools/maspsx/maspsx.py --aspsx-version=2.56 --expand-div

# asm/nonmatchings/ is pulled in by INCLUDE_ASM, so it is not assembled directly.
S_FILES  := $(shell find asm -name '*.s' -not -path 'asm/nonmatchings/*')
C_FILES  := $(wildcard src/*.c)
O_FILES  := $(patsubst %.s,$(BUILD)/%.o,$(S_FILES)) $(patsubst %.c,$(BUILD)/%.o,$(C_FILES))

all: $(BUILD)/SCUS_942.36
	@sha1sum -c checksum.sha1

$(BUILD)/%.o: %.s
	@mkdir -p $(dir $@)
	$(AS) $(ASFLAGS) -o $@ $<

$(BUILD)/src/%.o: src/%.c $(wildcard include/*.h)
	@mkdir -p $(dir $@)
	cpp $(CPPFLAGS) $< | $(CC1) $(CFLAGS) | $(MASPSX) | $(AS) $(ASFLAGS) -o $@

# Scratchpad globals (D_1F800xxx) referenced from C are defined automatically.
$(BUILD)/scratchpad_syms.txt: $(C_FILES)
	@mkdir -p $(BUILD)
	@grep -oh 'D_1F80[0-9A-F]\{4\}' $(C_FILES) | sort -u | sed 's/D_\(.*\)/D_\1 = 0x\1;/' > $@

$(BUILD)/$(TARGET).elf: $(O_FILES) $(TARGET).ld $(BUILD)/scratchpad_syms.txt
	$(LD) $(LDFLAGS) -o $@

$(BUILD)/SCUS_942.36: $(BUILD)/$(TARGET).elf
	$(OBJCOPY) -O binary $< $@

split:
	.venv/bin/python -m splat split $(TARGET).yaml

clean:
	rm -rf $(BUILD)

.PHONY: all split clean
