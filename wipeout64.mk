CROSS   ?= mips-linux-gnu-
AS      := $(CROSS)as
LD      := $(CROSS)ld
OBJCOPY := $(CROSS)objcopy
BUILD   := build
ELF     := wipeout64.elf

ASFLAGS := -EB -march=vr4300 -mabi=32 -mno-pdr -Iinclude

# Lista obiektow bierzemy ze skryptu linkera wygenerowanego przez splat
OBJS := $(shell grep -o 'build/[^()]*\.o' wipeout64.ld | sort -u)

all: $(ELF)

# splat nie tworzy pliku dla BSS - robimy pusty stub
asm/data/992F0.bss.s:
	@mkdir -p $(dir $@)
	@printf '.include "macro.inc"\n.section .bss\n' > $@

$(BUILD)/%.s.o: %.s
	@mkdir -p $(dir $@)
	$(AS) $(ASFLAGS) -o $@ $<

$(BUILD)/%.bin.o: %.bin
	@mkdir -p $(dir $@)
	printf '.section .data\n.incbin "$<"\n' | $(AS) $(ASFLAGS) -o $@ -

$(ELF): $(OBJS) wipeout64.ld undefined_funcs_auto.txt undefined_syms_auto.txt
	$(LD) -T wipeout64.ld -T undefined_funcs_auto.txt -T undefined_syms_auto.txt -Map $(BUILD)/wipeout64.map --no-check-sections -o $@ $(OBJS)

clean:
	rm -rf $(BUILD) $(ELF)

.PHONY: all clean
