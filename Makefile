TITLE := ORBIS BROWSER
VERSION := 0.1.0
TITLE_ID := ORBS00001
CONTENT_ID := IV0000-ORBS00001_00-ORBISBROWSER0001

LIBS := -lc -lkernel -lc++ -lSceVideoOut -lScePad -lSceUserService
TOOLCHAIN := $(OO_PS4_TOOLCHAIN)
OO_TOOLS ?= .oo-tools/bin/linux
INTDIR := workspace/x64/Debug
ELF := $(INTDIR)/orbis-browser.elf
CPPFILES := $(wildcard src/*.cpp)
OBJS := $(patsubst src/%.cpp,$(INTDIR)/%.o,$(CPPFILES))

CXXFLAGS := --target=x86_64-pc-freebsd12-elf -fPIC -funwind-tables -c -isysroot $(TOOLCHAIN) -isystem $(TOOLCHAIN)/include -isystem $(TOOLCHAIN)/include/c++/v1
LDFLAGS := -m elf_x86_64 -pie --script $(TOOLCHAIN)/link.x --eh-frame-hdr -L$(TOOLCHAIN)/lib $(LIBS) $(TOOLCHAIN)/lib/crt1.o
CCX := clang++
LD := ld.lld

.PHONY: all build-elf package clean
all: package
package: $(CONTENT_ID).pkg
build-elf: $(ELF)

$(INTDIR):
	mkdir -p $(INTDIR)

$(INTDIR)/%.o: src/%.cpp | $(INTDIR)
	$(CCX) $(CXXFLAGS) -o $@ $<

$(ELF): $(OBJS)
	$(LD) $(OBJS) -o $@ $(LDFLAGS)

eboot.bin: $(ELF)
	@test -x "$(OO_TOOLS)/create-fself" || (echo "Missing Linux create-fself in $(OO_TOOLS)" && exit 1)
	"$(OO_TOOLS)/create-fself" -in=$(ELF) -out=$(INTDIR)/orbis-browser.oelf --eboot "eboot.bin" --paid 0x3800000000000011

sce_sys/param.sfo: Makefile
	mkdir -p sce_sys
	"$(OO_TOOLS)/PkgTool.Core" sfo_new $@
	"$(OO_TOOLS)/PkgTool.Core" sfo_setentry $@ APP_TYPE --type Integer --maxsize 4 --value 1
	"$(OO_TOOLS)/PkgTool.Core" sfo_setentry $@ APP_VER --type Utf8 --maxsize 8 --value '$(VERSION)'
	"$(OO_TOOLS)/PkgTool.Core" sfo_setentry $@ ATTRIBUTE --type Integer --maxsize 4 --value 0
	"$(OO_TOOLS)/PkgTool.Core" sfo_setentry $@ CATEGORY --type Utf8 --maxsize 4 --value 'gd'
	"$(OO_TOOLS)/PkgTool.Core" sfo_setentry $@ CONTENT_ID --type Utf8 --maxsize 48 --value '$(CONTENT_ID)'
	"$(OO_TOOLS)/PkgTool.Core" sfo_setentry $@ DOWNLOAD_DATA_SIZE --type Integer --maxsize 4 --value 0
	"$(OO_TOOLS)/PkgTool.Core" sfo_setentry $@ SYSTEM_VER --type Integer --maxsize 4 --value 0
	"$(OO_TOOLS)/PkgTool.Core" sfo_setentry $@ TITLE --type Utf8 --maxsize 128 --value '$(TITLE)'
	"$(OO_TOOLS)/PkgTool.Core" sfo_setentry $@ TITLE_ID --type Utf8 --maxsize 12 --value '$(TITLE_ID)'
	"$(OO_TOOLS)/PkgTool.Core" sfo_setentry $@ VERSION --type Utf8 --maxsize 8 --value '$(VERSION)'

sce_sys/icon0.png:
	@test -s $@ || (echo 'Missing sce_sys/icon0.png; GitHub Actions must generate it before packaging.' && exit 1)

sce_sys/about/right.sprx:
	@test -s $@ || (echo 'Missing sce_sys/about/right.sprx from the OpenOrbis SDK.' && exit 1)

sce_module/libc.prx:
	@test -s $@ || (echo 'Missing sce_module/libc.prx from the OpenOrbis SDK.' && exit 1)

sce_module/libSceFios2.prx:
	@test -s $@ || (echo 'Missing sce_module/libSceFios2.prx from the OpenOrbis SDK.' && exit 1)

pkg.gp4: eboot.bin sce_sys/about/right.sprx sce_sys/param.sfo sce_sys/icon0.png sce_module/libc.prx sce_module/libSceFios2.prx
	"$(OO_TOOLS)/create-gp4" -out $@ --content-id=$(CONTENT_ID) --files "$^"

$(CONTENT_ID).pkg: pkg.gp4
	"$(OO_TOOLS)/PkgTool.Core" pkg_build $< .

clean:
	rm -rf $(CONTENT_ID).pkg pkg.gp4 eboot.bin sce_sys/param.sfo workspace
