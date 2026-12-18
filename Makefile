# Dragon Seeds matching build. Run it in WSL or Linux (docs/toolchain.md).
#
#   make setup    fetch the pinned tools (tools/setup.sh)
#   make extract  copy the boot exe from your disc into build/us/baserom/
#   make split    run splat: asm/us/ and the linker script
#   make          build build/us/SLUS_007.34 and check its SHA-1
#   make clean    remove build/us/ and asm/us/
#
# The disc is read from inputs/discs/ (docs/discs.md).

VERSION   ?= us
TOOLS     ?= $(HOME)/.local/share/dragonseeds/tools

ifeq ($(VERSION),us)
  EXE      := SLUS_007.34
  BASENAME := slus_007.34
  DISC     ?= inputs/discs/Dragon Seeds (USA).cue
  VERSION_DEFINE := -DVERSION_US
else
  $(error VERSION=$(VERSION) is not supported yet)
endif

BUILD     := build/$(VERSION)
ASM       := asm/$(VERSION)
CONFIG    := config/$(BASENAME).yaml
TARGET    := $(BUILD)/$(EXE)
ELF       := $(BUILD)/$(BASENAME).elf
LD_SCRIPT := $(BUILD)/$(BASENAME).ld
BASEROM   := $(BUILD)/baserom/$(EXE)

# Pinned tools (tools/setup.sh). Override one on the command line only to
# test a tool change. A tool change is a commit of its own.
CROSS   ?= $(TOOLS)/binutils/bin/mipsel-none-elf-
CC1     ?= $(TOOLS)/gcc-2.8.1/cc1
PYTHON  ?= $(TOOLS)/venv/bin/python
MASPSX  ?= $(PYTHON) $(TOOLS)/maspsx/maspsx.py
HOSTPY  ?= python3

CPP     := $(CROSS)cpp
AS      := $(CROSS)as
LD      := $(CROSS)ld
OBJCOPY := $(CROSS)objcopy

# Flags measured in docs/toolchain.md. The C goes through the pinned cpp and
# into cc1 on a pipe: the 32-bit cc1 cannot open files on /mnt/c (HANDOFF).
CPPFLAGS    := -P -undef -nostdinc -Iinclude $(VERSION_DEFINE) -D_LANGUAGE_C -DPSX
CC1FLAGS    := -quiet -O2 -G0 -mcpu=3000 -mgas -msoft-float -fgnu-linker
MASPSXFLAGS := --aspsx-version=2.56
ASFLAGS     := -EL -march=r3000 -mtune=r3000 -no-pad-sections -G0 -Iinclude -I.
LDFLAGS     := -EL --no-check-sections -nostdlib -Map $(BUILD)/$(BASENAME).map \
               -T $(LD_SCRIPT) -T $(BUILD)/undefined_syms_auto.txt \
               -T $(BUILD)/undefined_funcs_auto.txt

C_FILES     := $(shell find src -name '*.c' 2>/dev/null)
SPLIT_STAMP := $(BUILD)/.split

.PHONY: all setup extract split check clean link-objects
.DELETE_ON_ERROR:

all: check

setup:
	sh tools/setup.sh

$(BASEROM):
	@mkdir -p $(dir $@)
	$(HOSTPY) tools/disc.py extract "$(DISC)" $(EXE) --out $(dir $@)

extract: $(BASEROM)

# splat reads the exe at options.target_path, so the split copies it there
# first. The build later puts the built exe at the same path.
$(SPLIT_STAMP): $(CONFIG) config/symbol_addrs.$(VERSION).txt $(BASEROM)
	@mkdir -p $(BUILD)
	cp $(BASEROM) $(TARGET)
	rm -rf -- $(ASM)
	$(PYTHON) -m splat split $(CONFIG)
	touch $@

split: $(SPLIT_STAMP)

$(BUILD)/src/%.o: src/%.c $(SPLIT_STAMP)
	@mkdir -p $(dir $@)
	$(CPP) $(CPPFLAGS) $< | $(CC1) $(CC1FLAGS) -o $(BUILD)/src/$*.s0
	$(MASPSX) $(MASPSXFLAGS) < $(BUILD)/src/$*.s0 > $(BUILD)/src/$*.s
	$(AS) $(ASFLAGS) -o $@ $(BUILD)/src/$*.s

$(BUILD)/asm/%.o: asm/%.s $(SPLIT_STAMP)
	@mkdir -p $(dir $@)
	$(AS) $(ASFLAGS) -o $@ $<

# The object list is known only after the split: it is read from the
# linker script that splat wrote.
link-objects: $(SPLIT_STAMP)
	$(MAKE) --no-print-directory $$(sed -n 's|.*\(build/$(VERSION)/[^ )]*\.o\).*|\1|p' $(LD_SCRIPT) | sort -u)

$(ELF): $(SPLIT_STAMP) $(C_FILES) link-objects
	$(LD) $(LDFLAGS) -o $@

$(TARGET): $(ELF)
	$(OBJCOPY) -O binary $< $@
	$(HOSTPY) tools/pad_exe.py $@

check: $(TARGET)
	@echo "$$(sed -n 's/^sha1: //p' $(CONFIG))  $(TARGET)" | sha1sum -c -

clean:
	rm -rf -- $(BUILD) $(ASM)
