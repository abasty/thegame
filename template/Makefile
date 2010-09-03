export GAME_NAME := template
export ENGINE_DIR := ../engine
export BUILD_DIR := $(CURDIR)/build
export SOURCE_DIR := $(CURDIR)

all : debug

debug:
	mkdir -p $(BUILD_DIR)/debug
	$(MAKE) debug -C $(ENGINE_DIR)
	$(MAKE) debug -s -f Makefile.next TARGET=debug

release:
	mkdir -p $(BUILD_DIR)/release
	$(MAKE) release -C $(ENGINE_DIR)
	$(MAKE) release -s -f Makefile.next TARGET=release

win32:
	mkdir -p $(BUILD_DIR)/win32
	$(MAKE) win32 -C $(ENGINE_DIR)
	$(MAKE) win32 -s -f Makefile.next TARGET=win32

clean :
	-rm -rf $(BUILD_DIR)

.PHONY : all debug release clean win32

