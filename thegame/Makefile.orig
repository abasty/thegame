# This build is dependent on D3 sources in ../..
#
# prefered targets:
#
# debug (default target) : build an executable suitable for debuging. luc and d3 files are not
#     generated so the executable uses the source and unpacked versions of scripts and media
#
# distrib : build linux and win32 executables, compile lua scripts, merge files into main.d3 file
#     (including media files), copy all needed files in one place (build), strip and compress executables with upx,
#     remove temporary unused files.
#
# win32-installer : build a win32 installer (a setup.exe file) given a .iss file, wine installed and 
#     Inno Setup installed in wine (see this soft doc for info on creating .iss files)

# Path to D3 (Where are D3 sources (path to D3 Makefile), used to compile the software, Change it!)
export D3_PATH = ../engine

# Game CPP source directory (Where are software sources, Used to compile the software. Do not change it, normally)
export GAME_DIR = $(CURDIR)

# Game CPP sources files except main file. Use ${GAME_DIR}/myfile.cpp to add a file (used to compile the software, do not put the main cpp file here, see GAME_MAIN var. Change it!)
export GAME_SOURCES = CMeteor.cpp CBarrelLevel.cpp CSpacecraft.cpp CShuttle.cpp CLaser.cpp COrientedBillboardSceneNode.cpp

# Game name (used to package the software (distrib target), change it!)
export GAME_NAME = thegame

# CPP Main file (Main cpp file, change it!)
export GAME_MAIN = $(CURDIR)/CGame.cpp

# Tools (Do not change them! But still possible :). You need to have these tools installed to build release and distrib targets)
LUAC = luac
ZIP = zip
UPX = upx

### Do not edit from there #############################################################################################

# Directories
BUILD_DIR = build
DISTRIB_DIR = $(BUILD_DIR)/distrib

# Media filename
MEDIA_FILE = $(DISTRIB_DIR)/main.d3

# Get luc filenames from lua filenames
LUAS = $(wildcard *.lua)
TMP = $(addprefix $(DISTRIB_DIR)/, $(LUAS))
LUCS = $(TMP:.lua=.luc)

# "all" is "debug" to be compliant with most EDIs (Eclipse is my favorite...), please use distrib to make release builds
all : debug

debug :
	$(MAKE) -C ${D3_PATH} debug

release :
	$(MAKE) -C ${D3_PATH} release
	
win32 :
	$(MAKE) -C ${D3_PATH} win32

clean :
	-rm -rf $(BUILD_DIR)

# Build linux and win32 release targets. Remove temporary files, compress files, etc.
distrib : release win32 media
	-mkdir -p $(DISTRIB_DIR)
	
	cp $(BUILD_DIR)/release/$(GAME_NAME)  $(BUILD_DIR)/release/*.so $(BUILD_DIR)/release/*.sh $(DISTRIB_DIR)
	strip -s $(DISTRIB_DIR)/$(GAME_NAME)
	$(UPX) $(DISTRIB_DIR)/$(GAME_NAME)
	
	cp $(BUILD_DIR)/release-win32/$(GAME_NAME).exe $(BUILD_DIR)/release-win32/*.dll $(DISTRIB_DIR)
	i586-mingw32msvc-strip -s $(DISTRIB_DIR)/$(GAME_NAME).exe $(DISTRIB_DIR)/*.dll
	$(UPX) $(DISTRIB_DIR)/$(GAME_NAME).exe $(DISTRIB_DIR)/*.dll
	
	-rm $(LUCS)

# Add dependency on data files if possible
media : $(MEDIA_FILE)

# media file (media + luc files)
$(MEDIA_FILE) : $(DISTRIB_DIR) $(LUCS)
	-$(ZIP) -r $(MEDIA_FILE) media -x \*svn\*
	-$(ZIP) $(MEDIA_FILE) $(LUCS)

# lua => luc
$(DISTRIB_DIR)/%.luc : $(SOURCE_DIR)%.lua
	$(LUAC) -s -o $@ $<

$(DISTRIB_DIR) :
	-mkdir -p $@

# Build windows installer
win32-installer : $(BUILD_DIR)/setup.exe

$(BUILD_DIR)/setup.exe : win32
	wine "C:\Program Files\Inno Setup 5\Compil32.exe" /cc $(GAME_NAME).iss
	mv Output/setup.exe $(BUILD_DIR)/setup.exe
	rm -rf Output
	
# TODO: build Linux installer (.sh?, autopackage, automake?) (or deb package)


.PHONY : debug release win32 all clean distrib media win32-installer


