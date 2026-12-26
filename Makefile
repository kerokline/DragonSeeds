# Dragon Seeds matching build. Run it in WSL or Linux (docs/toolchain.md).
#
#   make setup    fetch the pinned tools (tools/setup.sh)
#   make extract  copy the boot exe and JOB/*.X from your disc into build/us/baserom/
#   make split    run splat on each image: asm/us/ and the linker scripts
#   make          build SLUS_007.34 and the seven JOB/*.X, and check each SHA-1
#   make clean    remove build/us/ and asm/us/
#
# Add VERSION=jp to do the same for the JP disc: SLPS_015.14, build/jp/ and
# asm/jp/. Each version has its own folders, so `make clean` for one version
# does not touch the other. The disc is read from inputs/discs/ (docs/discs.md).

VERSION   ?= us
TOOLS     ?= $(HOME)/.local/share/dragonseeds/tools

ifeq ($(VERSION),us)
  EXE      := SLUS_007.34
  BASENAME := slus_007.34
  DISC     ?= inputs/discs/Dragon Seeds (USA).cue
  VERSION_DEFINE := -DVERSION_US
  # GCC 2.8.0 built the US game code (docs/toolchain.md). GCC 2.8.1 gives the
  # same objects for all files but two: the record copies of JOB/SM.X
  # 0x800CFCA4 and JOB/TM.X 0x800A20F8 match only with 2.8.0.
  CC1 ?= $(TOOLS)/gcc-2.8.0/cc1
  # These US functions match only with the Cygnus compiler that built the JP
  # game code: the SDK-like block of JOB/DM.X, 0x800A8C74-0x800A91DC, with
  # nop in its jal and jr ra delay slots (docs/toolchain.md).
  CDK_FILES := $(addprefix src/job/dm/,800A8C80.c 800A8CFC.c 800A8D1C.c \
               800A8D58.c 800A8D94.c 800A8DB8.c)
  # These US functions of JOB/DM.X (0x800A8B50-0x800A8FE8) do a lui for each
  # global, in the register that the load or la writes. GCC 2.8.1 does this
  # with -mno-split-addresses.
  NOSPLIT_FILES := $(addprefix src/job/dm/,800A8B50.c 800A8BDC.c 800A8ECC.c \
                   800A8F5C.c)
  # The LZSS file, 0x80016AE0-0x80017104, was built with GCC 2.7.2 and
  # assembled by an older ASPSX, 2.34. GCC 2.8.1 writes the epilogue and one
  # delay slot of the first three functions differently. The last four
  # functions give the same objects with GCC 2.8.1, -mno-split-addresses and
  # ASPSX 2.34.
  GCC272_FILES := $(addprefix src/main/,80016AE0.c 80016B78.c 80016E48.c \
                  80017064.c 80017088.c 800170AC.c 800170BC.c)
  # These US functions after the PsyQ library (0x80051090-0x8005186C) have
  # the divide-by-zero and overflow checks of an expanded div. maspsx writes
  # them with --expand-div.
  EXPANDDIV_FILES := src/main/80051090.c
  # These US functions of JOB/DM.X (0x800A8DDC-0x800A9110) were built by the
  # Cygnus compiler with -fpic, which writes `la` and `lw sym` as macros. An
  # assembler in reorder mode then filled some delay slots: it moved the
  # instruction before a jump into the slot when the jump does not depend on
  # it. GNU as does the same, so these files skip maspsx (--passthrough).
  # include/reorder.inc makes `move` an addu, as ASPSX writes it.
  REORDER_FILES := $(addprefix src/job/dm/,800A8DDC.c 800A8FE8.c 800A907C.c \
                   800A9128.c)
else ifeq ($(VERSION),jp)
  EXE      := SLPS_015.14
  BASENAME := slps_015.14
  DISC     ?= inputs/discs/Dragon Seeds - Saishuu Shinka Keitai (Japan).cue
  VERSION_DEFINE := -DVERSION_JP
  # Cygnus GCC cygnus-2.7.2-970404 built the JP game code (docs/toolchain.md).
  CC1 ?= $(TOOLS)/gcc-2.7.2-cdk/cc1
  # These JP functions match only with GCC 2.8.1. Their code is the same on
  # both discs (docs/toolchain.md, "JP compiler").
  GCC281_FILES := src/job/dm/800A8B1C.c src/job/vs/800C4478.c \
                  src/job/vs/800B0B68.c
  # The JP twins of the US files with other settings use the same settings
  # as on US (docs/toolchain.md, section 6). The JP twins of the US
  # CDK_FILES use the Cygnus compiler, the JP default, so they need no list.
  # The JP twins of these JOB/DM.X functions (JP 0x800A6CB0, 0x800A6D3C,
  # 0x800A702C, 0x800A70BC) match only with GCC 2.8.1 and
  # -mno-split-addresses.
  NOSPLIT_FILES := $(addprefix src/job/dm/,800A8B50.c 800A8BDC.c 800A8ECC.c \
                   800A8F5C.c)
  GCC281_FILES += $(NOSPLIT_FILES)
  # The JP twins of these LZSS functions (JP 0x800158C4, 0x8001595C,
  # 0x80015C2C, 0x80015E48-0x80015ED8) match with GCC 2.7.2 and ASPSX 2.34,
  # as on US.
  GCC272_FILES := $(addprefix src/main/,80016AE0.c 80016B78.c 80016E48.c \
                  80017064.c 80017088.c 800170AC.c 800170BC.c)
  # The JP twin of 80051090.c (JP 0x8004F818) has the same expanded div
  # checks as on US.
  EXPANDDIV_FILES := src/main/80051090.c
  # The JP twins of the US REORDER_FILES (JP 0x800A6F3C, 0x800A7148,
  # 0x800A71DC, 0x800A7288) match with the same settings as on US: -fpic, GNU as in
  # reorder mode, and include/reorder.inc.
  REORDER_FILES := $(addprefix src/job/dm/,800A8DDC.c 800A8FE8.c 800A907C.c \
                   800A9128.c)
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
PYTHON  ?= $(TOOLS)/venv/bin/python
MASPSX  ?= $(PYTHON) $(TOOLS)/maspsx/maspsx.py
HOSTPY  ?= python3

CPP     := $(CROSS)cpp
AS      := $(CROSS)as
LD      := $(CROSS)ld
OBJCOPY := $(CROSS)objcopy

# Flags measured in docs/toolchain.md. The C goes through the pinned cpp and
# into cc1 on a pipe: the 32-bit cc1 cannot open files on /mnt/c (HANDOFF).
CPPFLAGS    := -P -undef -nostdinc -Iinclude -I$(BUILD)/gen $(VERSION_DEFINE) -D_LANGUAGE_C -DPSX
CC1FLAGS    := -quiet -O3 -G0 -mcpu=3000 -mgas -msoft-float -fgnu-linker
MASPSXFLAGS := --aspsx-version=2.56
ASFLAGS     := -EL -march=r3000 -mtune=r3000 -no-pad-sections -G0 -Iinclude -I.
LDFLAGS     := -EL --no-check-sections -nostdlib -Map $(BUILD)/$(BASENAME).map \
               -T $(LD_SCRIPT) -T $(BUILD)/undefined_syms_auto.txt \
               -T $(BUILD)/undefined_funcs_auto.txt

C_FILES     := $(shell find src -name '*.c' 2>/dev/null)
# A data file, src/**/data*.c, defines objects and holds no value: the values
# come from the disc (docs/native-data.md).
DATA_FILES  := $(foreach f,$(C_FILES),$(if $(filter data%,$(notdir $(f))),$(f)))
# A BSS file, src/main/bss*.c, defines objects with no value (include/bss.h).
BSS_FILES   := $(foreach f,$(C_FILES),$(if $(filter bss%,$(notdir $(f))),$(f)))
SPLIT_STAMP := $(BUILD)/.split

# The JOB overlays (docs/overlays.md). Each is a raw image with no header and
# has its own splat config, config/job/<name>.<version>.yaml.
JOBS        := CM DM O1 SM TM VM VS
lc           = $(shell echo $(1) | tr A-Z a-z)
JOB_CHECKS  := $(foreach j,$(JOBS),check-job_$(call lc,$(j)))
JOB_STAMPS  := $(foreach j,$(JOBS),$(BUILD)/.split-job_$(call lc,$(j)))

.PHONY: all setup extract split check clean check-cc1 link-objects-% check-job_%
.DELETE_ON_ERROR:

all: check $(JOB_CHECKS)

setup:
	sh tools/setup.sh

# An install from before 2026-12-25 has a cc1 with a fault. Stop before the first
# object, and not with a difference in JOB/SM.X (docs/toolchain.md, section 9).
check-cc1:
	@$(HOSTPY) tools/fix_cc1.py --check $(TOOLS)

$(BASEROM):
	@mkdir -p $(dir $@)
	$(HOSTPY) tools/disc.py extract "$(DISC)" $(EXE) --out $(dir $@)

extract: $(BASEROM) $(foreach j,$(JOBS),$(BUILD)/baserom/JOB/$(j).X)

# splat reads the exe at options.target_path, so the split copies it there
# first. The build later puts the built exe at the same path.
# overlay_funcs has the overlay functions that the exe tables point to. Only the
# exe config lists it.
$(SPLIT_STAMP): $(CONFIG) config/symbol_addrs.$(VERSION).txt config/overlay_funcs.symbol_addrs.$(VERSION).txt $(BASEROM)
	@mkdir -p $(BUILD)
	cp $(BASEROM) $(TARGET)
	rm -rf -- $(ASM)
	$(PYTHON) -m splat split $(CONFIG)
	touch $@

split: $(SPLIT_STAMP) $(JOB_STAMPS)

# include/exe.h declares the objects of the exe for all images, so an object
# depends on the shared headers too.
$(BUILD)/src/%.o: src/%.c $(wildcard include/*.h) $(SPLIT_STAMP) $(JOB_STAMPS) | check-cc1
	@mkdir -p $(dir $@)
	$(CPP) $(CPPFLAGS) $< | $(CC1) $(CC1FLAGS) -o $(BUILD)/src/$*.s0
	$(MASPSX) $(MASPSXFLAGS) < $(BUILD)/src/$*.s0 > $(BUILD)/src/$*.s
	$(AS) $(ASFLAGS) -o $@ $(AS_PRELUDE) $(BUILD)/src/$*.s

# The values of a data file. gendata.py reads the types from the C file and the
# bytes from the image of your disc. The output is game data: it stays in build/.
$(BUILD)/gen/%.h: src/%.c tools/native/gendata.py $(wildcard include/*.h) $(SPLIT_STAMP) $(JOB_STAMPS)
	$(HOSTPY) tools/native/gendata.py values $< --version $(VERSION) --cpp $(CPP) --out $@

$(foreach f,$(DATA_FILES),$(eval $(BUILD)/$(f:.c=.o): $(BUILD)/gen/$(f:src/%.c=%.h)))

# This file has local tables with values from the disc: data_files.c defines them as objects.
$(BUILD)/src/job/vs/8009FCE0.o: $(BUILD)/gen/job/vs/data_files.h

# An object depends on the headers in the folder of its C file.
$(foreach f,$(C_FILES),$(if $(wildcard $(dir $(f))*.h),$(eval $(BUILD)/$(f:.c=.o): $(wildcard $(dir $(f))*.h))))
$(foreach f,$(DATA_FILES),$(eval $(BUILD)/gen/$(f:src/%.c=%.h): $(wildcard $(dir $(f))*.h)))

# A file that a different compiler built gets that compiler.
$(patsubst src/%.c,$(BUILD)/src/%.o,$(GCC281_FILES)): CC1 := $(TOOLS)/gcc-2.8.1/cc1
$(patsubst src/%.c,$(BUILD)/src/%.o,$(CDK_FILES)): CC1 := $(TOOLS)/gcc-2.7.2-cdk/cc1
$(patsubst src/%.c,$(BUILD)/src/%.o,$(NOSPLIT_FILES)): CC1FLAGS += -mno-split-addresses
$(patsubst src/%.c,$(BUILD)/src/%.o,$(GCC272_FILES)): CC1 := $(TOOLS)/gcc-2.7.2/cc1
$(patsubst src/%.c,$(BUILD)/src/%.o,$(GCC272_FILES)): MASPSXFLAGS := --aspsx-version=2.34
$(patsubst src/%.c,$(BUILD)/src/%.o,$(EXPANDDIV_FILES)): MASPSXFLAGS += --expand-div
# With .comm, the section and the alignment of a definition have no effect.
$(patsubst src/%.c,$(BUILD)/src/%.o,$(BSS_FILES)): CC1FLAGS += -fno-common
$(patsubst src/%.c,$(BUILD)/src/%.o,$(REORDER_FILES)): CC1 := $(TOOLS)/gcc-2.7.2-cdk/cc1
$(patsubst src/%.c,$(BUILD)/src/%.o,$(REORDER_FILES)): CC1FLAGS += -fpic
$(patsubst src/%.c,$(BUILD)/src/%.o,$(REORDER_FILES)): MASPSXFLAGS += --passthrough
$(patsubst src/%.c,$(BUILD)/src/%.o,$(REORDER_FILES)): AS_PRELUDE := include/reorder.inc

$(BUILD)/asm/%.o: asm/%.s $(SPLIT_STAMP)
	@mkdir -p $(dir $@)
	$(AS) $(ASFLAGS) -o $@ $<

# The object list is known only after the split: it is read from the
# linker script that splat wrote, $(BUILD)/<basename>.ld.
link-objects-%:
	$(MAKE) --no-print-directory $$(sed -n 's|.*\(build/$(VERSION)/[^ )]*\.o\).*|\1|p' $(BUILD)/$*.ld | sort -u)

$(ELF): $(SPLIT_STAMP) $(C_FILES) link-objects-$(BASENAME)
	$(LD) $(LDFLAGS) -o $@

# objcopy does not write BSS. pad_exe.py adds zeros up to the size in the
# exe header: all of BSS for US, and the start of BSS for JP.
$(TARGET): $(ELF)
	$(OBJCOPY) -O binary $< $@
	$(HOSTPY) tools/pad_exe.py $@

check: $(TARGET)
	@echo "$$(sed -n 's/^sha1: //p' $(CONFIG))  $(TARGET)" | sha1sum -c -

# One set of rules for each overlay. $(1) is the file name (CM) and $(2) the
# basename (job_cm). An overlay has no header and no stored BSS, so objcopy
# writes the whole file and no padding step follows.
define JOB_RULES
$(BUILD)/baserom/JOB/$(1).X:
	@mkdir -p $(BUILD)/baserom
	$(HOSTPY) tools/disc.py extract "$(DISC)" JOB/$(1).X --out $(BUILD)/baserom

# An overlay can have its own region map (config/job/<name>.symbol_addrs.<version>.txt).
$(BUILD)/.split-$(2): config/job/$(call lc,$(1)).$(VERSION).yaml config/symbol_addrs.$(VERSION).txt $(wildcard config/job/$(call lc,$(1)).symbol_addrs.$(VERSION).txt) $(BUILD)/baserom/JOB/$(1).X
	@mkdir -p $(BUILD)/JOB
	cp $(BUILD)/baserom/JOB/$(1).X $(BUILD)/JOB/$(1).X
	rm -rf -- $(ASM)/job/$(call lc,$(1))
	$(PYTHON) -m splat split config/job/$(call lc,$(1)).$(VERSION).yaml
	touch $$@

$(BUILD)/$(2).elf: $(BUILD)/.split-$(2) $(C_FILES) link-objects-$(2)
	$(LD) -EL --no-check-sections -nostdlib -Map $(BUILD)/$(2).map \
	    -T $(BUILD)/$(2).ld -T $(BUILD)/$(2)_undefined_syms_auto.txt \
	    -T $(BUILD)/$(2)_undefined_funcs_auto.txt -o $$@

$(BUILD)/JOB/$(1).X: $(BUILD)/$(2).elf
	$(OBJCOPY) -O binary $$< $$@

check-$(2): $(BUILD)/JOB/$(1).X
	@echo "$$$$(sed -n 's/^sha1: //p' config/job/$(call lc,$(1)).$(VERSION).yaml)  $$<" | sha1sum -c -
endef

$(foreach j,$(JOBS),$(eval $(call JOB_RULES,$(j),job_$(call lc,$(j)))))

clean:
	rm -rf -- $(BUILD) $(ASM)
