### Think to generate a Makefile.inc depending on the target in the top level Makefile, then include it in each Makefile.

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
BINARY_DIR := $(BUILD_DIR)$(TARGET)/main/

# List of files
SOURCES := main.cpp
BINARIES := $(addprefix $(BINARY_DIR), $(SOURCES:.cpp=.o))

### Add engine and other objects from other directories
#BINARIES += $(BUILD_DIR)$(TARGET)/

# Include directories
INCLUDE_DIRECTORIES := -I$(ENGINE_DIR)linux/irrlicht/include -I$(ENGINE_DIR)linux/lua/include -I$(ENGINE_DIR)linux/ode/include -I$(ENGINE_DIR)linux/irrklang/include -I$(ENGINE_DIR)
win32: INCLUDE_DIRECTORIES += -I$(ENGINE_DIR)win32/pthreads/include/pthread

# Libraries
LINK_LIBRARIES := -lIrrlicht -llua -lode  -lIrrKlang 
debug release: LINK_LIBRARIES += -lpthread -lGL -lXxf86vm
win32: LINK_LIBRARIES += -lpthreadGCE2 -lopengl32 -lgdi32 -lwinmm

# Libraries directories
debug release: LINK_DIRECTORIES := -L$(ENGINE_DIR)linux/lua/lib -L$(ENGINE_DIR)linux/irrlicht/lib -L$(ENGINE_DIR)linux/ode/lib -L$(ENGINE_DIR)linux/irrklang/lib -L$(BINARY_DIR)
win32: LINK_DIRECTORIES := -L$(ENGINE_DIR)win32/irrlicht/lib -L$(ENGINE_DIR)win32/pthreads/lib -L$(ENGINE_DIR)win32/lua/lib -L$(ENGINE_DIR)win32/ode/lib -L$(ENGINE_DIR)win32/irrklang/lib -L$(BINARY_DIR)

# CXXFLAGS
debug: CXXFLAGS := -g -Wall -DLUA_USE_LINUX 
release: CXXFLAGS := -Wall -fexpensive-optimizations -O3 -DLUA_USE_LINUX
win32: CXXFLAGS := -Wall -mms-bitfields -D_IRR_STATIC_LIB_ -D__GNUWIN32__ -D_WIN32 -DWIN32 -D_WINDOWS -D_MBCS -D_USRDLL -fexpensive-optimizations -O3

# Include header dependencies generated in the last build thanks to -MMD
-include $(wildcard $(BINARY_DIR)*.d)

# Targets to build
win32: directories $(BINARIES) $(BINARY_DIR)pthreadGCE2.dll $(BINARY_DIR)irrKlang.dll
debug release: directories $(BINARIES) $(BINARY_DIR)libIrrKlang.so $(BINARY_DIR)$(GAME_NAME)

directories:
	mkdir -p $(BINARY_DIR)

# Build rules

$(BINARY_DIR)$(GAME_NAME) : $(BINARIES)
	@echo Linking $@
	@echo $(LINK_DIRECTORIES)
	$(CXX) -o $@ $(BINARIES) $(LINK_DIRECTORIES) $(LINK_LIBRARIES)

$(BINARY_DIR)%.o : %.cpp
	@echo Compiling $@
#	@echo $(ENGINE_DIR)
#	@echo $(INCLUDE_DIRECTORIES)
	$(CXX) $(INCLUDE_DIRECTORIES) -MMD -c $(CXXFLAGS) $< -o $@

$(BINARY_DIR)libIrrKlang.so : $(ENGINE_DIR)linux/irrklang/lib/libIrrKlang.so
	@echo Copying $@
	cp $< $@

$(BINARY_DIR)irrKlang.dll : $(ENGINE_DIR)win32/irrklang/bin/irrKlang.dll
	@echo Copying $@
	cp $< $@

$(BINARY_DIR)pthreadGCE2.dll : $(ENGINE_DIR)win32/pthreads/bin/pthreadGCE2.dll
	@echo Copying $@
	cp $< $@


