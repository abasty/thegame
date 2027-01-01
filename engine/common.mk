#### Tools
LUAC := luac
ZIP := zip
UPX := upx
GENVOICES := $(ENGINE_DIR)/tools/genvoices.sh

#### Cross tools
ifeq ($(TARGET), win32)
	CC=i586-mingw32msvc-gcc
	CXX=i586-mingw32msvc-g++
	LD=i586-mingw32msvc-ld
	AR=i586-mingw32msvc-ar
	AS=i586-mingw32msvc-as
	NM=i586-mingw32msvc-nm
	STRIP=i586-mingw32msvc-strip
	RANLIB=i586-mingw32msvc-ranlib
	DLLTOOL=i586-mingw32msvc-dlltool
	OBJDUMP=i586-mingw32msvc-objdump
	RC=i586-mingw32msvc-windres
	HOST_CC=gcc

	SUF=.exe
endif

#### Directories

# Objects
OBJECTS_DIR := $(BUILD_DIR)/$(TARGET)

# Search Paths for sources
vpath %.cpp $(SOURCE_DIRS) $(ENGINE_DIR)
vpath %.lua $(CURDIR)/scripts $(ENGINE_DIR)

#### Files

# Get all cpp and lua source files
SOURCES := $(foreach dir, $(SOURCE_DIRS) $(ENGINE_DIR), $(wildcard $(dir)/*.cpp))
# La cible test remplace main.cpp (point d'entrée du jeu) par les tests
ifeq ($(TARGET), test)
SOURCES := $(filter-out %/main.cpp, $(SOURCES)) $(wildcard $(CURDIR)/tests/*.cpp)
vpath %.cpp $(CURDIR)/tests
endif
SOURCES_LUA := $(foreach dir, $(CURDIR)/scripts $(ENGINE_DIR), $(wildcard $(dir)/*.lua))
SOURCES_VOICES := $(foreach dir, $(VOICES_DIR) $(ENGINE_DIR), $(wildcard $(dir)/*.voice))

# Translate each source file name into its object file name
OBJECTS := $(addprefix $(OBJECTS_DIR)/, $(notdir $(SOURCES:.cpp=.o)))
OBJECTS_LUA := $(addprefix $(CURDIR)/scripts/, $(notdir $(SOURCES_LUA:.lua=.luc)))
OBJECTS_VOICES := $(BUILD_DIR)/voices.stamp

# Game binary
GAME_BINARY := $(OBJECTS_DIR)/$(GAME_NAME)$(SUF)

# Game data
MEDIA_FILE := $(OBJECTS_DIR)/main.d3

#### Compilation/Link directories and options

# Include directories
INCLUDE_DIRECTORIES := -I/usr/include/irrlicht -I/usr/include/lua5.2 -I/usr/include/ode -I$(ENGINE_DIR) $(addprefix -I, $(SOURCE_DIRS)) -I$(ENGINE_DIR)/../irrklang/include
win32: INCLUDE_DIRECTORIES += -I$(ENGINE_DIR)/win32/pthreads/include/pthread

# Libraries
LINK_LIBRARIES := -lIrrlicht -llua5.2 -lode
debug release test: LINK_LIBRARIES += -lpthread -lGL -lX11 -lXxf86vm -lIrrKlang
win32: LINK_LIBRARIES += -lpthreadGCE2 -lopengl32 -lgdi32 -lwinmm -lIrrKlang

# Libraries directories
# debug release: LINK_DIRECTORIES := -L$(ENGINE_DIR)/linux/lua/lib -L$(ENGINE_DIR)/linux/irrlicht/lib -L$(ENGINE_DIR)/linux/ode/lib -L$(ENGINE_DIR)/linux/irrklang/lib -L$(OBJECTS_DIR)
debug release test: LINK_DIRECTORIES := -L$(ENGINE_DIR)/../irrklang/bin/linux-gcc-64 -L$(OBJECTS_DIR)
win32: LINK_DIRECTORIES := -L$(ENGINE_DIR)/win32/irrlicht/lib -L$(ENGINE_DIR)/win32/pthreads/lib -L$(ENGINE_DIR)/win32/lua/lib -L$(ENGINE_DIR)/win32/ode/lib -L$(ENGINE_DIR)/win32/irrklang/lib -L$(OBJECTS_DIR)

# CXXFLAGS
debug test: CXXFLAGS := -g -Wall -DLUA_USE_LINUX -include $(ENGINE_DIR)/all.h -pipe
release: CXXFLAGS := -Wall -fexpensive-optimizations -O3 -DLUA_USE_LINUX -include $(ENGINE_DIR)/all.h -pipe
win32: CXXFLAGS := -Wall -mms-bitfields -D_IRR_STATIC_LIB_ -D__GNUWIN32__ -D_WIN32 -DWIN32 -D_WINDOWS -D_MBCS -D_USRDLL -fexpensive-optimizations -O3 -include $(ENGINE_DIR)/all.h -pipe

#### Rules

# Include header dependencies generated in the last build thanks to -MMD
-include $(wildcard $(OBJECTS_DIR)/*.d)

# pre compiled headers
$(GCH_DIR)/all.$(TARGET).h.gch : $(ENGINE_DIR)/all.h
	@echo Generating precompiled header $@
	$(CXX) $(INCLUDE_DIRECTORIES) -c $(CXXFLAGS) $< -o $@

# Binary
$(GAME_BINARY) : $(OBJECTS)
	@echo Linking $@
	$(CXX) -o $@ $(OBJECTS) $(LINK_DIRECTORIES) $(LINK_LIBRARIES)

# Objects
$(OBJECTS_DIR)/%.o : %.cpp
	@echo Compiling $@
	$(CXX) $(INCLUDE_DIRECTORIES) -MMD -c $(CXXFLAGS) $< -o $@

# Lua to Luc
$(CURDIR)/scripts/%.luc : %.lua
	@echo Compiling lua file $@
	$(LUAC) -s -o $@ $<

# Pre-built libraries
$(OBJECTS_DIR)/libIrrKlang.so : $(ENGINE_DIR)/../irrklang/bin/linux-gcc-64/libIrrKlang.so
	@echo Copying $@
	cp $< $@

$(OBJECTS_DIR)/irrKlang.dll : $(ENGINE_DIR)/win32/irrklang/bin/irrKlang.dll
	@echo Copying $@
	cp $< $@

$(OBJECTS_DIR)/pthreadGCE2.dll : $(ENGINE_DIR)/win32/pthreads/bin/pthreadGCE2.dll
	@echo Copying $@
	cp $< $@

$(OBJECTS_DIR)/$(GAME_NAME).sh :
	@echo Generating $@
	cp $(ENGINE_DIR)/run.sh $@
	@echo 'LD_LIBRARY_PATH=$$DIR exec $$DIR/$(GAME_NAME) $$*' >>$@
	chmod +x $@

# Windows installer
$(BUILD_DIR)/setup.exe :
	wine "C:\Program Files\Inno Setup 5\Compil32.exe" /cc $(GAME_NAME).iss
	mv Output/setup.exe $(BUILD_DIR)/setup.exe
	rm -rf Output

$(OBJECTS_VOICES) : $(SOURCES_VOICES)
	rm -rf $(CURDIR)/media/voices 2>/dev/null
	mkdir -p $(CURDIR)/media/voices 2>/dev/null
	$(GENVOICES) $(VOICES_DIR) $(CURDIR)/media/voices
	touch $@

#### Targets

# pre compiled headers
win32 debug release test : $(GCH_DIR)/all.$(TARGET).h.gch

# Binary
win32 debug release test: $(GAME_BINARY) $(OBJECTS_LUA) $(OBJECTS_DIR)/libIrrKlang.so
debug release test: $(OBJECTS_DIR)/$(GAME_NAME).sh

# Pre-built libraries
win32: $(OBJECTS_DIR)/pthreadGCE2.dll $(OBJECTS_DIR)/irrKlang.dll
# debug release: $(OBJECTS_DIR)/libIrrKlang.so

# Voices
win32 debug release : $(OBJECTS_VOICES)

# Distrib (release and win32 targets have been made before in Makefile)
distrib :
	cp $(BUILD_DIR)/release/$(GAME_NAME)  $(BUILD_DIR)/release/*.so $(BUILD_DIR)/release/*.sh $(OBJECTS_DIR)
	strip -s $(OBJECTS_DIR)/$(GAME_NAME)
	$(UPX) $(OBJECTS_DIR)/$(GAME_NAME)
	cp $(BUILD_DIR)/win32/$(GAME_NAME).exe $(BUILD_DIR)/win32/*.dll $(OBJECTS_DIR)
	i586-mingw32msvc-strip -s $(OBJECTS_DIR)/$(GAME_NAME).exe $(OBJECTS_DIR)/*.dll
	$(UPX) $(OBJECTS_DIR)/$(GAME_NAME).exe $(OBJECTS_DIR)/*.dll
	-rm $(MEDIA_FILE)
	-$(ZIP) -r $(MEDIA_FILE) media -x \*svn\*
	if [ -n "$(OBJECTS_LUA)" ]; then $(ZIP) $(MEDIA_FILE) scripts/*.luc ; fi

# Windows installer

# Build windows installer (win32 target has been made before in Makefile)
win32-installer : $(BUILD_DIR)/setup.exe

.PHONY : all debug release clean win32 distrib win32-installer
