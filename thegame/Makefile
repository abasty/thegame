export SOURCE_DIRS := $(CURDIR)/entities $(CURDIR)/levels $(CURDIR)/nodes $(CURDIR)/main
export HEADER_DIRS := $(SOURCE_DIRS)
export GAME_NAME := $(notdir $(CURDIR))
export ENGINE_DIR := $(CURDIR)/../engine
export BUILD_DIR := $(CURDIR)/build

all : debug

debug release win32:
	@mkdir -p $(BUILD_DIR)/$@
	@$(MAKE) -s $@ -f $(ENGINE_DIR)/Makefile.common TARGET=$@

distrib: release win32
	@mkdir -p $(BUILD_DIR)/$@
	@$(MAKE) -s $@ -f $(ENGINE_DIR)/Makefile.common TARGET=$@

# Should the prerequite be distrib ? (media files, compressed executables, ...)
win32-installer: win32	
	@$(MAKE) -s $@ -f $(ENGINE_DIR)/Makefile.common TARGET=$@

clean :
	@echo Cleaning all targets.
	@-rm -rf $(BUILD_DIR)

.PHONY : all debug release clean win32

