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
	@$(MAKE) -k -s $@ -f $(ENGINE_DIR)/common.mk TARGET=$@

# Tests sans fenêtre (mode --headless) : compile build/test/thegame puis le lance.
# test : version complète ; test-short : mêmes tests, simulations plus courtes.
TEST_SHORT_STEPS := 2000

test-build:
	@mkdir -p $(BUILD_DIR)/test
	@mkdir -p $(GCH_DIR)
	@$(MAKE) -k -s test -f $(ENGINE_DIR)/common.mk TARGET=test

test: test-build
	@env -u DISPLAY $(BUILD_DIR)/test/$(GAME_NAME).sh

test-short: test-build
	@env -u DISPLAY $(BUILD_DIR)/test/$(GAME_NAME).sh $(TEST_SHORT_STEPS)

distrib: release win32
	@mkdir -p $(BUILD_DIR)/$@
	@$(MAKE) -s $@ -f $(ENGINE_DIR)/common.mk TARGET=$@

# TODO: Should the prerequite be distrib ? (media files, compressed executables, ...)
win32-installer: win32
	@$(MAKE) -s $@ -f $(ENGINE_DIR)/common.mk TARGET=$@

clean :
	@echo "Cleaning all targets (use clean-all to also remove precompiled headers)."
	@-rm -rf $(BUILD_DIR)
	@-rm -f scripts/*.luc

clean-headers :
	@echo Cleaning headers.
	@-rm -rf $(GCH_DIR)

clean-all : clean clean-headers

.PHONY : all debug release test test-build test-short clean win32 clean-headers clean-all
