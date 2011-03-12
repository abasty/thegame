export SOURCE_DIRS := $(CURDIR)/entities $(CURDIR)/levels $(CURDIR)/nodes $(CURDIR)/main
export HEADER_DIRS := $(SOURCE_DIRS)
export GAME_NAME := $(notdir $(CURDIR))
export VOICES_DIR := $(CURDIR)/media-src/voices

export ENGINE_DIR := $(CURDIR)/../engine
export BUILD_DIR := $(CURDIR)/build
export GCH_DIR := $(ENGINE_DIR)/all.h.gch

all : debug

debug release win32:
	@mkdir -p $(BUILD_DIR)/$@
	@mkdir -p $(GCH_DIR)
	@$(MAKE) -s $@ -f $(ENGINE_DIR)/Makefile.common TARGET=$@

distrib: release win32
	@mkdir -p $(BUILD_DIR)/$@
	@$(MAKE) -s $@ -f $(ENGINE_DIR)/Makefile.common TARGET=$@

# TODO: Should the prerequite be distrib ? (media files, compressed executables, ...)
win32-installer: win32	
	@$(MAKE) -s $@ -f $(ENGINE_DIR)/Makefile.common TARGET=$@

clean :
	@echo "Cleaning all targets (use clean-all to also remove clean headers)."
	@-rm -rf $(BUILD_DIR)
	@-rm scripts/*.luc
	
clean-headers :
	@echo Cleaning headers.
	@-rm -rf $(GCH_DIR)
	
clean-all : clean clean-headers

.PHONY : all debug release clean win32 clean-headers clean-all

