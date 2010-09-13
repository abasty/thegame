# mingw cross tools
ifeq ($(TARGET), win32)
	export CC=i586-mingw32msvc-gcc
	export CXX=i586-mingw32msvc-g++
	export LD=i586-mingw32msvc-ld
	export AR=i586-mingw32msvc-ar
	export AS=i586-mingw32msvc-as
	export NM=i586-mingw32msvc-nm
	export STRIP=i586-mingw32msvc-strip
	export RANLIB=i586-mingw32msvc-ranlib
	export DLLTOOL=i586-mingw32msvc-dlltool
	export OBJDUMP=i586-mingw32msvc-objdump
	export RC=i586-mingw32msvc-windres
	export HOST_CC=gcc
endif

# Directories
BINARY_DIR := $(BUILD_DIR)/$(TARGET)/engine/

# List of files
SOURCES := CEngine.cpp CLevel.cpp CEntity.cpp CRandomGenerator.cpp CAutomata.cpp IEventSensible.cpp
BINARIES := $(addprefix $(BINARY_DIR), $(SOURCES:.cpp=.o))

# Include directories
INCLUDE_DIRECTORIES := -Ilinux/irrlicht/include -Ilinux/lua/include -Ilinux/ode/include -Ilinux/irrklang/include
#INCLUDE_DIRECTORIES := -Ilinux/irrlicht/include -Ilinux/lua/include -Ilinux/ode/include -Ilinux/irrklang/include -I$(BINARY_DIR)
win32: INCLUDE_DIRECTORIES += -Iwin32/pthreads/include/pthread

# Libraries
LINK_LIBRARIES := -lIrrlicht -llua -lode  -lirrKlang 
debug release: LINK_LIBRARIES += -lpthread -lGL -lXxf86vm
win32: LINK_LIBRARIES += -lpthreadGCE2 -lopengl32 -lgdi32 -lwinmm

# Libraries directories
debug release: LINK_DIRECTORIES := -Llinux/lua/lib -Llinux/irrlicht/lib -Llinux/ode/lib -Llinux/irrklang/lib
win32: LINK_DIRECTORIES := -Lwin32/irrlicht/lib -Lwin32/pthreads/lib -Lwin32/lua/lib -Lwin32/ode/lib -Lwin32/irrklang/lib

# CXXFLAGS
debug: CXXFLAGS := -g -Wall -DLUA_USE_LINUX 
release: CXXFLAGS := -Wall -fexpensive-optimizations -O3 -DLUA_USE_LINUX
win32: CXXFLAGS := -Wall -mms-bitfields -D_IRR_STATIC_LIB_ -D__GNUWIN32__ -D_WIN32 -DWIN32 -D_WINDOWS -D_MBCS -D_USRDLL -fexpensive-optimizations -O3

# Include header dependencies generated in the last build thanks to -MMD
-include $(wildcard $(BINARY_DIR)*.d)

# Targets to build
win32: directories $(BINARIES) $(BINARY_DIR)pthreadGCE2.dll $(BINARY_DIR)irrKlang.dll
debug release: directories $(BINARIES) $(BINARY_DIR)libIrrKlang.so

directories:
	mkdir -p $(BINARY_DIR)

# Build rules
$(BINARY_DIR)%.o : %.cpp
	@echo Building $@
	$(CXX) $(INCLUDE_DIRECTORIES) -MMD -c $(CXXFLAGS) $< -o $@

$(BINARY_DIR)libIrrKlang.so : linux/irrklang/lib/libIrrKlang.so
	@echo Copying $@
	cp $< $@

$(BINARY_DIR)irrKlang.dll : win32/irrklang/bin/irrKlang.dll
	@echo Copying $@
	cp $< $@

$(BINARY_DIR)pthreadGCE2.dll : win32/pthreads/bin/pthreadGCE2.dll
	@echo Copying $@
	cp $< $@

.PHONY : all debug release clean win32 directories
