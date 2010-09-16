export GAME_NAME := template

export ENGINE_DIR := $(CURDIR)/../engine
export SOURCE_DIRS := $(CURDIR)/main

export BUILD_DIR := $(CURDIR)/build

all : debug

debug release win32:
	@mkdir -p $(BUILD_DIR)/$@
	@$(MAKE) -s $@ -f $(ENGINE_DIR)/Makefile.common TARGET=$@

clean :
	-rm -rf $(BUILD_DIR)

.PHONY : all debug release clean win32

