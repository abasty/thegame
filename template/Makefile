export GAME_NAME := template
export ENGINE_DIR := $(CURDIR)/../engine/
export BUILD_DIR := $(CURDIR)/build/

all : debug

debug:
	mkdir -p $(BUILD_DIR)/debug
	$(MAKE) debug -C $(ENGINE_DIR) TARGET=debug
	$(MAKE) debug -C main TARGET=debug

release:
	mkdir -p $(BUILD_DIR)/release
	$(MAKE) release -C $(ENGINE_DIR) TARGET=release
	$(MAKE) release -C main TARGET=release

win32:
	mkdir -p $(BUILD_DIR)/win32
	$(MAKE) win32 -C $(ENGINE_DIR) TARGET=win32
	$(MAKE) win32 -C main TARGET=win32

clean :
	-rm -rf $(BUILD_DIR)

.PHONY : all debug release clean win32

