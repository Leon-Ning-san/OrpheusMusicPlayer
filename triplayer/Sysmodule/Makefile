#---------------------------------------------------------------------------------
.DEFAULT_GOAL := all
#---------------------------------------------------------------------------------
ifndef DEVKITPRO
$(error DEVKITPRO is not present in your environment)
endif
include $(DEVKITPRO)/libnx/switch_rules

VER_MAJOR ?= 1
VER_MINOR ?= 1
VER_MICRO ?= 1

TARGET      := sys-triplayer
BUILD       := build
INCLUDES    := include $(BUILD)/hdrs ../Common/include ../../src ../../deps
SOURCES     := source ../Common/source
DATA        := data
LIBS        := -lnx -lSQLite -lm
LIBDIRS     := $(PORTLIBS) $(LIBNX) $(CURDIR)/../Common/libs/SQLite

HEADDIR     := $(BUILD)/hdrs
OBJDIR      := $(BUILD)/objs
DEPDIR      := $(BUILD)/deps
ARCH        := -march=armv8-a+crc+crypto -mtune=cortex-a57 -mtp=soft -fPIE

INCLUDE     := $(foreach dir,$(INCLUDES),-I$(CURDIR)/$(dir)) $(foreach dir,$(LIBDIRS),-I$(dir)/include)
ASFLAGS     := -g $(ARCH)
LD          := $(CXX)
LDFLAGS     := -specs=$(DEVKITPRO)/libnx/switch.specs -g $(ARCH) -Wl,--gc-sections
LIBPATHS    := $(foreach dir,$(LIBDIRS),-L$(dir)/lib)
APP_JSON    := $(CURDIR)/$(TARGET).json
OUTPUT      := $(CURDIR)/$(TARGET)

DEFINES     := -D__SWITCH__ -D_SYSMODULE_ -DDR_FLAC_NO_OGG -DSTB_VORBIS_NO_PUSHDATA_API \
               -DVER_MAJOR=$(VER_MAJOR) -DVER_MINOR=$(VER_MINOR) -DVER_MICRO=$(VER_MICRO) \
               -DVER_STRING=\"$(VER_MAJOR).$(VER_MINOR).$(VER_MICRO)\"
CFLAGS      := -g -Wall -Os -ffunction-sections -fdata-sections $(ARCH) $(DEFINES) $(INCLUDE)
CXXFLAGS    := $(CFLAGS) -fno-rtti -std=gnu++20 -fno-exceptions

BINFILES    := $(shell find $(DATA)/ -type f)
OFILES_BIN  := $(addsuffix .o,$(BINFILES:$(DATA)/%=$(OBJDIR)/%))
HFILES_BIN  := $(addsuffix .h,$(subst .,_,$(BINFILES:$(DATA)/%=$(HEADDIR)/%)))

CFILES      := $(foreach dir,$(SOURCES),$(shell find $(dir)/ -name "*.c"))
CPPFILES    := $(foreach dir,$(SOURCES),$(shell find $(dir)/ -name "*.cpp"))

# Clean-room decoders from root src/
EXTRA_CFILES := ../../src/decode.c ../../src/util.c
EXTRA_OFILES := $(OBJDIR)/extra_decode.o $(OBJDIR)/extra_util.o

OFILES      := $(filter %.o, $(foreach dir,$(SOURCES),$(CPPFILES:$(dir)/%.cpp=$(OBJDIR)/%.o))) \
               $(filter %.o, $(foreach dir,$(SOURCES),$(CFILES:$(dir)/%.c=$(OBJDIR)/%.o))) \
               $(EXTRA_OFILES)
DEPS        := $(filter %.d, $(foreach dir,$(SOURCES),$(CPPFILES:$(dir)/%.cpp=$(DEPDIR)/%.d)))
TREE        := $(sort $(patsubst %/,%,$(dir $(OFILES))))

ifeq "$(MAKECMDGOALS)" ""
-include $(DEPS)
endif

.PHONY: all clean $(HEADDIR)

all: $(OUTPUT).nsp

$(OUTPUT).nsp: $(OUTPUT).nso $(OUTPUT).npdm
	@echo "Built: $(notdir $@)"

$(OUTPUT).npdm: $(APP_JSON)
	@npdmtool $< $@

$(OUTPUT).nso: $(OUTPUT).elf
	@elf2nso $< $@

$(OUTPUT).elf: $(OFILES) $(OFILES_BIN)
	@echo Linking $(TARGET).elf
	@$(LD) $(LDFLAGS) $(OFILES) $(OFILES_BIN) $(LIBPATHS) $(LIBS) -o $@

$(OFILES): | $(OFILES_BIN)
$(OFILES_BIN): $(HFILES_BIN)
$(HFILES_BIN): | $(HEADDIR)

$(OBJDIR)/extra_decode.o: ../../src/decode.c | $(TREE)
	@echo Compiling decode.c...
	@$(CC) -MMD -MP -MF $(DEPDIR)/extra_decode.d $(CFLAGS) -o $@ -c $<

$(OBJDIR)/extra_util.o: ../../src/util.c | $(TREE)
	@echo Compiling util.c...
	@$(CC) -MMD -MP -MF $(DEPDIR)/extra_util.d $(CFLAGS) -o $@ -c $<

.SECONDEXPANSION:
define crule
$(OBJDIR)/%.o: $(1)/%.c | $$$$(@D)
	@echo Compiling $$*.o...
	@$(CC) -MMD -MP -MF $$(@:$$(OBJDIR)/%.o=$$(DEPDIR)/%.d) $$(CFLAGS) -o $$@ -c $$<
endef
define cpprule
$(OBJDIR)/%.o: $(1)/%.cpp | $$$$(@D)
	@echo Compiling $$*.o...
	@$(CXX) -MMD -MP -MF $$(@:$$(OBJDIR)/%.o=$$(DEPDIR)/%.d) $$(CXXFLAGS) -o $$@ -c $$<
endef

$(foreach source,$(SOURCES),$(eval $(call crule,$(source))))
$(foreach source,$(SOURCES),$(eval $(call cpprule,$(source))))

clean:
	@echo Cleaning Sysmodule build files...
	@rm -rf $(BUILD) $(TARGET).nsp $(TARGET).nso $(TARGET).npdm $(TARGET).elf

$(TREE): %:
	@mkdir -p $@
	@mkdir -p $(@:$(OBJDIR)%=$(DEPDIR)%)
$(HEADDIR):
	@mkdir -p $@

$(HEADDIR)/%_ini.h: $(DATA)/%.ini
	@echo "#include <cstddef>" > $@
	@echo "extern const uint8_t `(echo $(<F) | sed -e 's/^\([0-9]\)/_\1/' -e 's/[^A-Za-z0-9_]/_/g')`_end[];" >> $@
	@echo "extern const uint8_t `(echo $(<F) | sed -e 's/^\([0-9]\)/_\1/' -e 's/[^A-Za-z0-9_]/_/g')`[];" >> $@
	@echo "extern const uint32_t `(echo $(<F) | sed -e 's/^\([0-9]\)/_\1/' -e 's/[^A-Za-z0-9_]/_/g')`_size;" >> $@

$(OBJDIR)/%.ini.o: $(DATA)/%.ini
	@echo "Converting $<..."
	@bin2s $< | $(AS) -o $@
