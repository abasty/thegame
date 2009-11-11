### List of source files
export SOURCES = CCore.cpp
 
### Main source file
export MAIN_SOURCE = $(GAME_MAIN)

### Build directories
ifdef GAME_DIR
	export BUILD_DIR = $(GAME_DIR)/build
else
	export BUILD_DIR = $(CURDIR)/build
endif

debug:
	mkdir -p $(BUILD_DIR)/debug
	$(MAKE) -s -f Makefile.linux TARGET=debug CXXFLAGS='-g -Wall'

release:
	mkdir -p $(BUILD_DIR)/release
	$(MAKE) -s -f Makefile.linux TARGET=release CXXFLAGS='-Wall -fexpensive-optimizations -O3'

win32:
	mkdir -p $(BUILD_DIR)/release-win32
	$(MAKE) -s -f Makefile.win32 TARGET=release-win32 CXXFLAGS='-Wall -mms-bitfields -D_IRR_STATIC_LIB_ -D__GNUWIN32__ -D_WIN32 -DWIN32 -D_WINDOWS -D_MBCS -D_USRDLL -fexpensive-optimizations -O3'

all : debug release win32

clean :
	-rm -rf $(BUILD_DIR)

.PHONY : all debug release clean win32 samples ninjaVSdwarf


