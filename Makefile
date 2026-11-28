TARGET   := scus_942.36
BUILD    := build
CROSS    := mips64-linux-gnu-
AS       := $(CROSS)as
LD       := $(CROSS)ld
OBJCOPY  := $(CROSS)objcopy
ASFLAGS  := -EL -mabi=32 -march=r3000 -mtune=r3000 -no-pad-sections -G0 -Iinclude
LDFLAGS  := -EL -m elf32ltsmip --no-check-sections -nostdlib -T $(TARGET).ld \
            -T undefined_funcs_auto.txt -T undefined_syms_auto.txt -Map $(BUILD)/$(TARGET).map

S_FILES  := $(shell find asm -name '*.s')
O_FILES  := $(patsubst %.s,$(BUILD)/%.o,$(S_FILES))

all: $(BUILD)/SCUS_942.36
	@sha1sum -c checksum.sha1

$(BUILD)/%.o: %.s
	@mkdir -p $(dir $@)
	$(AS) $(ASFLAGS) -o $@ $<

$(BUILD)/$(TARGET).elf: $(O_FILES) $(TARGET).ld
	$(LD) $(LDFLAGS) -o $@

$(BUILD)/SCUS_942.36: $(BUILD)/$(TARGET).elf
	$(OBJCOPY) -O binary $< $@

split:
	.venv/bin/python -m splat split $(TARGET).yaml

clean:
	rm -rf $(BUILD)

.PHONY: all split clean
