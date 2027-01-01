//
// C++ Implementation: CEngine
//
// Description:
//
//
// Author: Alain Basty <alain.basty@free.fr>, (C) 2009
//
// Copyright: See COPYING file that comes with this distribution
//
//

#include <getopt.h>
#include <pthread.h>
#include <unistd.h>

#include "irrlicht.h"
#include "ode/ode.h"

#include "CEngine.h"
#include "CEntity.h"
#include "CLuaContext.h"

using namespace irr;
using namespace irr::scene;

CEngine *Engine = NULL;

// ---------------------------------------------------------------------------
// Helper: resolve a key-name string (e.g. "KEY_UP") to its EKEY_CODE value.
// Handles letters (KEY_KEY_A..Z), digits (KEY_KEY_0..9), function keys
// (KEY_F1..F24), numpad (KEY_NUMPAD0..9), and a table of special keys.
// ---------------------------------------------------------------------------
static EKEY_CODE _parseKeyCode(const c8 *name)
{
    if (!name) return KEY_NONE;

    // Short aliases: KEY_C / KEY_0
    if (strncmp(name, "KEY_", 4) == 0 && name[4] != '\0' && name[5] == '\0')
    {
        char c = name[4];
        if (c >= 'A' && c <= 'Z') return (EKEY_CODE)c;
        if (c >= '0' && c <= '9') return (EKEY_CODE)c;
    }

    // Letters and digits: KEY_KEY_X codes match the ASCII value of X
    if (strncmp(name, "KEY_KEY_", 8) == 0 && name[8] != '\0' && name[9] == '\0')
    {
        char c = name[8];
        if (c >= 'A' && c <= 'Z') return (EKEY_CODE)c;
        if (c >= '0' && c <= '9') return (EKEY_CODE)c;
    }

    // Function keys KEY_F1 .. KEY_F24
    if (strncmp(name, "KEY_F", 5) == 0 && name[5] != '\0')
    {
        int n = atoi(name + 5);
        if (n >= 1 && n <= 24) return (EKEY_CODE)(KEY_F1 + (n - 1));
    }

    // Numpad KEY_NUMPAD0 .. KEY_NUMPAD9
    if (strncmp(name, "KEY_NUMPAD", 10) == 0 && name[10] != '\0' && name[11] == '\0')
    {
        char c = name[10];
        if (c >= '0' && c <= '9') return (EKEY_CODE)(KEY_NUMPAD0 + (c - '0'));
    }

    // Lookup table for special keys
    static const struct { const c8 *name; EKEY_CODE code; } table[] = {
        { "KEY_UP",        KEY_UP        },
        { "KEY_DOWN",      KEY_DOWN      },
        { "KEY_LEFT",      KEY_LEFT      },
        { "KEY_RIGHT",     KEY_RIGHT     },
        { "KEY_SPACE",     KEY_SPACE     },
        { "KEY_ESCAPE",    KEY_ESCAPE    },
        { "KEY_RETURN",    KEY_RETURN    },
        { "KEY_TAB",       KEY_TAB       },
        { "KEY_BACK",      KEY_BACK      },
        { "KEY_SHIFT",     KEY_SHIFT     },
        { "KEY_LSHIFT",    KEY_LSHIFT    },
        { "KEY_RSHIFT",    KEY_RSHIFT    },
        { "KEY_CONTROL",   KEY_CONTROL   },
        { "KEY_LCONTROL",  KEY_LCONTROL  },
        { "KEY_RCONTROL",  KEY_RCONTROL  },
        { "KEY_MENU",      KEY_MENU      },
        { "KEY_LMENU",     KEY_LMENU     },
        { "KEY_RMENU",     KEY_RMENU     },
        { "KEY_PRIOR",     KEY_PRIOR     },
        { "KEY_NEXT",      KEY_NEXT      },
        { "KEY_END",       KEY_END       },
        { "KEY_HOME",      KEY_HOME      },
        { "KEY_INSERT",    KEY_INSERT    },
        { "KEY_DELETE",    KEY_DELETE    },
        { "KEY_CAPITAL",   KEY_CAPITAL   },
        { "KEY_PAUSE",     KEY_PAUSE     },
        { "KEY_LBUTTON",   KEY_LBUTTON   },
        { "KEY_RBUTTON",   KEY_RBUTTON   },
        { "KEY_MBUTTON",   KEY_MBUTTON   },
        { nullptr,         KEY_NONE      },
    };
    for (int i = 0; table[i].name; i++)
        if (strcmp(name, table[i].name) == 0)
            return table[i].code;

    return KEY_NONE;
}
// ---------------------------------------------------------------------------

class CCoreEventReceiver : public IEventReceiver
{
public:
    CCoreEventReceiver() {}

    virtual bool OnEvent(const SEvent &event)
    {
        return Engine->dispatchEvent(event);
    };
};

// classes to access irrlicht file system from irrklang
class CIrrlichtFileReader : public IFileReader
{
    io::IReadFile *File;

public:
    CIrrlichtFileReader(io::IReadFile *aFile)
    {
        File = aFile;
    }

    virtual ~CIrrlichtFileReader()
    {
        File->drop();
    };

    virtual ik_s32 read(void *buffer, ik_u32 sizeToRead)
    {
        return File->read(buffer, sizeToRead);
    }

    virtual bool seek(ik_s32 finalPos, bool relativeMovement = false)
    {
        return File->seek(finalPos, relativeMovement);
    }

    virtual ik_s32 getSize()
    {
        return File->getSize();
    }

    virtual ik_s32 getPos()
    {
        return File->getPos();
    }

    virtual const ik_c8 *getFileName()
    {
        return File->getFileName().c_str();
    }
};

class CIrrlichtFileFactory : public IFileFactory
{
    io::IFileSystem *FileSystem;

public:
    CIrrlichtFileFactory(io::IFileSystem *aFileSystem)
    {
        FileSystem = aFileSystem;
    }

    virtual IFileReader *createFileReader(const ik_c8 *filename)
    {
        return new CIrrlichtFileReader(FileSystem->createAndOpenFile(filename));
    }
};

CEngine::CEngine(int argc, char *argv[])
{
    video::E_DRIVER_TYPE driverType = video::EDT_OPENGL;
    bool fullscreen = false;
    bool headless = false;
    core::stringc baseDirectory;

    _argc = argc;
    _argv = argv;
    _isFullscreen = false;

    const struct option long_options[] =
        {
            {"geometry", 1, 0, 'g'},
            {"fullscreen", 0, 0, 'f'},
            {"soft-rendering", 0, 0, 'b'},
            {"headless", 0, 0, 'H'}, // pas de fenêtre ni de son (tests)
            {0, 0, 0, 0}};

    int c;
    int option_index;

    Engine = this;
    for (u32 k = 0; k < KEY_KEY_CODES_COUNT; k++)
    {
        _keyBindingIndex[k][0] = KEY_BINDING_NOT_FOUND;
        _keyBindingIndex[k][1] = KEY_BINDING_NOT_FOUND;
        _keyPressedState[k] = false;
    }
    _luaControls = nullptr;
    driver = 0;
    device = 0;
    scene = 0;
    gui = 0;
    u32 fps = 60;
    dt_ms = 1000 / fps;                  // Time between two frames in ms (i.e. 1000ms / 25fps = 400ms)
    dt_s = (dReal)dt_ms / (dReal)1000.0; // Time between two frames in seconds (i.e. dt_ms / 1000)
    level = 0;

    width = 1600;
    height = 900;

    while ((c = getopt_long(argc, argv, "g:f:b", long_options, &option_index)) != -1)
    {
        switch (c)
        {
        case 'g':
        {
            int W, H;
            char *end;
            W = strtoul(optarg, &end, 0);
            if (W <= 0)
                break;
            H = strtoul(++end, NULL, 0);
            if (H <= 0)
                break;
            width = W;
            height = H;
            break;
        }
        case 'b':
            driverType = video::EDT_BURNINGSVIDEO;
            break;
        case 'H':
            headless = true;
            break;
        case 'f':
            fullscreen = true;
            _isFullscreen = true;
        default:
            break;
        }
    }

    // TODO Enable Shadows
    /*	device = createDevice(driverType, core::dimension2d<u32>(width, height),
        16, fullscreen, false, false, new CCoreEventReceiver());*/

    // Mode headless : driver vidéo nul (aucun serveur X11 requis).
    if (headless)
        driverType = video::EDT_NULL;

    SIrrlichtCreationParameters params;
    params.DriverType = driverType;
    params.WindowSize = core::dimension2d<u32>(width, height);
    params.Bits = 16;
    params.Fullscreen = fullscreen;
    params.EventReceiver = new CCoreEventReceiver();
    params.AntiAlias = 8;
    device = createDeviceEx(params);

    if (device == 0)
        return; // could not create selected driver.

    // Open Sound and link to irrlicht file system
    sound = headless ? createIrrKlangDevice(ESOD_NULL) : createIrrKlangDevice();
    if (sound == 0)
        return;
    CIrrlichtFileFactory *fileFactory = new CIrrlichtFileFactory(device->getFileSystem());
    sound->addFileFactory(fileFactory);
    fileFactory->drop();

    // Open ODE physics engine
    dInitODE2(0);

    driver = device->getVideoDriver();
    scene = device->getSceneManager();
    collider = scene->getSceneCollisionManager();
    gui = device->getGUIEnvironment();
    fileSystem = device->getFileSystem();
    timer = device->getTimer();
    scene->getParameters()->setAttribute(COLLADA_CREATE_SCENE_INSTANCES, true);
    driver->setTextureCreationFlag(video::ETCF_ALWAYS_32_BIT, true);
    font = gui->getBuiltInFont();

    // Add local folders for dev phase
    fileSystem->addFileArchive(".", true, true, irr::io::EFAT_FOLDER);
    fileSystem->addFileArchive("media", true, true, irr::io::EFAT_FOLDER);

    // Add media zip files for prod phase
    baseDirectory = fileSystem->getAbsolutePath(fileSystem->getFileDir(argv[0]));
    bool mediaLoaded = fileSystem->addFileArchive("main.d3", true, true, irr::io::EFAT_ZIP);
    if (!mediaLoaded)
        mediaLoaded = fileSystem->addFileArchive((baseDirectory + "/main.d3").c_str(), true, true, irr::io::EFAT_ZIP);
    if (!mediaLoaded)
        device->getLogger()->log("No media file archive found.", ELL_WARNING);

    //	fileSystem->changeWorkingDirectoryTo(baseDirectory.c_str());

    // NOTE: we can change "time speed" for replay action
    //timer->setSpeed(0.5);

    nextFrameTime = timer->getRealTime();

    _loadKeyBindings("scripts/controls.lua");

    //	init(timer->getTime());
}

CEngine::~CEngine()
{
    if (_luaControls)
        lua_close(_luaControls);
    device->closeDevice();
    device->drop();
    sound->drop();
    fputs("\n", stdout);
    fflush(stdout);
}

void CEngine::registerForEvents(IEventHandler *eventHandler)
{
    eventHandlerList.push_back(eventHandler);
}

void CEngine::unRegisterForEvents(IEventHandler *eventHandler)
{
    for (list<IEventHandler *>::Iterator i = eventHandlerList.begin(); i != eventHandlerList.end(); i++)
    {
        if (*i == eventHandler)
        {
            eventHandlerList.erase(i);
            break;
        }
    }
}

// Helper: extract (keycode, pressed) from a mouse button event; returns KEY_NONE if not a button event.
static EKEY_CODE _mouseButtonKey(const SEvent &event, bool &pressed)
{
    if (event.EventType != EET_MOUSE_INPUT_EVENT) return KEY_NONE;
    switch (event.MouseInput.Event)
    {
    case EMIE_LMOUSE_PRESSED_DOWN: pressed = true;  return KEY_LBUTTON;
    case EMIE_LMOUSE_LEFT_UP:      pressed = false; return KEY_LBUTTON;
    case EMIE_RMOUSE_PRESSED_DOWN: pressed = true;  return KEY_RBUTTON;
    case EMIE_RMOUSE_LEFT_UP:      pressed = false; return KEY_RBUTTON;
    case EMIE_MMOUSE_PRESSED_DOWN: pressed = true;  return KEY_MBUTTON;
    case EMIE_MMOUSE_LEFT_UP:      pressed = false; return KEY_MBUTTON;
    default: return KEY_NONE;
    }
}

bool CEngine::dispatchEvent(const SEvent &event)
{
    // Mouse buttons are treated like key bindings via KEY_LBUTTON / KEY_RBUTTON / KEY_MBUTTON.
    if (event.EventType == EET_MOUSE_INPUT_EVENT && !_keyBindings.empty())
    {
        bool pressed = false;
        EKEY_CODE mouseKey = _mouseButtonKey(event, pressed);
        if (mouseKey != KEY_NONE)
        {
            s32 idx = _keyBindingIndex[(s32)mouseKey][pressed ? 1 : 0];
            if (idx != KEY_BINDING_NOT_FOUND)
            {
                SEvent mapped;
                mapped.EventType          = EET_USER_EVENT;
                mapped.UserEvent.UserData1 = idx;
                mapped.UserEvent.UserData2 = 0;

                bool handled = false;
                for (list<IEventHandler *>::Iterator j = eventHandlerList.begin(); j != eventHandlerList.end(); j++)
                    if ((handled = (*j)->handleEvent(mapped)))
                        break;
                return handled;
            }
        }
    }

    // If the key event matches a semantic binding, dispatch a user event instead.
    if (event.EventType == EET_KEY_INPUT_EVENT && !_keyBindings.empty())
    {
        s32 key = (s32)event.KeyInput.Key;
        if (key >= 0 && key < (s32)KEY_KEY_CODES_COUNT)
        {
            bool pressed = event.KeyInput.PressedDown;

            // Ignore repeated key events while the physical key state does not change.
            // This avoids flooding the event pipeline when a key is kept pressed.
            if (_keyPressedState[key] == pressed)
                return true;

            _keyPressedState[key] = pressed;

            s32 idx = _keyBindingIndex[key][pressed ? 1 : 0];
            if (idx != KEY_BINDING_NOT_FOUND)
            {
                SEvent mapped;
                mapped.EventType          = EET_USER_EVENT;
                mapped.UserEvent.UserData1 = idx;
                mapped.UserEvent.UserData2 = 0;

                bool handled = false;
                for (list<IEventHandler *>::Iterator j = eventHandlerList.begin(); j != eventHandlerList.end(); j++)
                    if ((handled = (*j)->handleEvent(mapped)))
                        break;
                return handled;
            }
        }
    }

    bool handled = false;
    for (list<IEventHandler *>::Iterator i = Engine->eventHandlerList.begin(); i != Engine->eventHandlerList.end(); i++)
        if ((handled = (*i)->handleEvent(event)))
            break;
    return handled;
}

stringc CEngine::getActionName(const SEvent &event) const
{
    if (event.EventType != EET_USER_EVENT)
        return stringc();
    s32 idx = event.UserEvent.UserData1;
    if (idx < 0 || (u32)idx >= _keyBindings.size())
        return stringc();
    return _keyBindings[idx].action;
}

void CEngine::_loadKeyBindings(const c8 *filename)
{
    // Load and compile controls.lua once, keep state in _luaControls
    if (_luaControls)
        lua_close(_luaControls);

    io::IReadFile *file = fileSystem->createAndOpenFile(filename);
    if (!file)
    {
        device->getLogger()->log("Controls config not found", filename, ELL_WARNING);
        return;
    }

    long size = file->getSize();
    c8 *buf = new c8[size + 1];
    file->read(buf, size);
    buf[size] = '\0';
    file->drop();

    _luaControls = luaL_newstate();
    luaL_openlibs(_luaControls);

    if (luaL_dostring(_luaControls, buf) != 0)
    {
        device->getLogger()->log("Error in controls config", lua_tostring(_luaControls, -1), ELL_ERROR);
        delete[] buf;
        lua_close(_luaControls);
        _luaControls = nullptr;
        return;
    }
    delete[] buf;
}

void CEngine::_loadControlsSection(const c8 *sectionName)
{
    if (!_luaControls)
        return;

    lua_getglobal(_luaControls, "controls_sections");
    if (!lua_istable(_luaControls, -1))
    {
        device->getLogger()->log("controls.lua: \"controls_sections\" table not found", "", ELL_WARNING);
        lua_pop(_luaControls, 1);
        return;
    }

    const c8 *requestedSection = (sectionName && sectionName[0] != '\0') ? sectionName : "global";
    lua_getfield(_luaControls, -1, requestedSection);
    if (!lua_istable(_luaControls, -1))
    {
        device->getLogger()->log("controls.lua: section not found", requestedSection, ELL_WARNING);
        lua_pop(_luaControls, 2);
        return;
    }

    int len = (int)luaL_len(_luaControls, -1);
    for (int i = 1; i <= len; i++)
    {
        lua_rawgeti(_luaControls, -1, i);
        if (!lua_istable(_luaControls, -1)) { lua_pop(_luaControls, 1); continue; }

        lua_getfield(_luaControls, -1, "key");
        lua_getfield(_luaControls, -2, "pressed");
        lua_getfield(_luaControls, -3, "action");

        const char *keyName = lua_tostring(_luaControls, -3);
        bool pressed        = lua_toboolean(_luaControls, -2) != 0;
        const char *action  = lua_tostring(_luaControls, -1);

        if (keyName && action)
        {
            EKEY_CODE code = _parseKeyCode(keyName);
            if (code != KEY_NONE)
            {
                SKeyBinding b;
                b.keyCode     = code;
                b.pressedDown = pressed;
                b.action      = action;
                _keyBindings.push_back(b);

                s32 slot = pressed ? 1 : 0;
                s32 idx = (s32)_keyBindings.size() - 1;
                _keyBindingIndex[(u32)code][slot] = idx;
            }
            else
            {
                device->getLogger()->log("controls.lua: unknown key", keyName, ELL_WARNING);
            }
        }

        lua_pop(_luaControls, 4);
    }

    lua_pop(_luaControls, 2);
}

void CEngine::clearControlsConfig()
{
    _keyBindings.clear();
    for (u32 k = 0; k < KEY_KEY_CODES_COUNT; k++)
    {
        _keyBindingIndex[k][0] = KEY_BINDING_NOT_FOUND;
        _keyBindingIndex[k][1] = KEY_BINDING_NOT_FOUND;
        _keyPressedState[k] = false;
    }
}

void CEngine::loadControlsSection(const c8 *sectionName)
{
    _loadControlsSection(sectionName);
}

void CEngine::enterLevel(CLevel *level)
{
    // this->level is set to level in CLevel constructor
}

void CEngine::exitLevel()
{
    if (level)
        delete level;
    // this->level is set to 0 in CLevel destructor
}

void CEngine::say2D(const c8 *voice, const c8 *textID)
{
    c8 fileName[1024];
    snprintf(fileName, 1024, "media/voices/%s-%s.wav", voice, textID);
    if (Engine->fileSystem->existFile(fileName))
        Engine->sound->play2D(fileName);
    else
        Engine->device->getLogger()->log("Sound missing", fileName, ELL_ERROR);
}

void CEngine::exitLoop(s32 status)
{
    isRunning = false;
    exitState = status;
}

void CEngine::toggleFullscreen()
{
    // Build a new argv: copy original args, remove any existing -f/--fullscreen,
    // then append --fullscreen if we were windowed.
    // We allocate a fixed-size array; no more than _argc+2 entries needed.
    char **newArgv = new char *[_argc + 2];
    int n = 0;
    for (int i = 0; i < _argc; i++)
    {
        if (strcmp(_argv[i], "--fullscreen") == 0 ||
            strcmp(_argv[i], "-f")           == 0)
            continue;
        newArgv[n++] = _argv[i];
    }
    if (!_isFullscreen)
        newArgv[n++] = (char *)"--fullscreen";
    newArgv[n] = nullptr;

    device->closeDevice();
    execv(_argv[0], newArgv);
    // execv only returns on error
    delete[] newArgv;
    device->getLogger()->log("toggleFullscreen: execv failed", ELL_ERROR);
}

core::rect<s32> CEngine::getViewport() const
{
    core::dimension2d<u32> sz = driver->getScreenSize();
    s32 W = (s32)sz.Width;
    s32 H = (s32)sz.Height;
    s32 vw, vh;
    if (W * 9 > H * 16)        // wider than 16:9 → pillarbox (black left/right)
    {
        vw = H * 16 / 9;
        vh = H;
    }
    else if (W * 9 < H * 16)   // taller than 16:9 → letterbox (black top/bottom)
    {
        vw = W;
        vh = W * 9 / 16;
    }
    else                        // exactly 16:9
    {
        vw = W;
        vh = H;
    }
    s32 x = (W - vw) / 2;
    s32 y = (H - vh) / 2;
    return core::rect<s32>(x, y, x + vw, y + vh);
}

// Un pas de simulation, tel que la boucle principale l'exécute. L'horloge
// n'est consultée que pour la pause : le niveau avance toujours de dt_ms.
void CEngine::stepSimulation()
{
    if (!timer->isStopped())
        level->step();
}

s32 CEngine::enterLoop()
{
    isRunning = true;
    while (isRunning)
    {
        // Check device and driver
        if (!device->run() || !driver)
        {
            exitLoop();
            break;
        }

        // Adjust frame rate
        if (timer->getRealTime() < nextFrameTime)
        {
            device->sleep(2, false);
            continue;
        }
        nextFrameTime = timer->getRealTime() + dt_ms;

        // Step current level
        stepSimulation();

        // TODO: here we can jump over frames if needed
        if (!isRunning)
            break;

        // Clear full screen to black so letterbox/pillarbox bars stay black
        core::dimension2d<u32> sz = driver->getScreenSize();
        core::rect<s32> vp = getViewport();
        driver->beginScene(true, true, video::SColor(255, 0, 0, 0));

        // Set 16:9 viewport and camera aspect for 3D rendering.
        // Also set it on the camera so that ICameraSceneNode::render() doesn't
        // reset the driver viewport back to full-screen when scene->drawAll() runs.
        driver->setViewPort(vp);
        scene::ICameraSceneNode *cam = scene->getActiveCamera();
        if (cam)
        {
            cam->setAspectRatio(16.0f / 9.0f);
        }

        level->draw();
        // After level->draw() the viewport is already restored to full-screen
        // by CLevel::draw(). Paint bars on top as the definitive safety net.
        const video::SColor black(255, 0, 0, 0);
        if (vp.UpperLeftCorner.Y > 0) // letterbox
        {
            driver->draw2DRectangle(black, core::rect<s32>(0, 0, (s32)sz.Width, vp.UpperLeftCorner.Y));
            driver->draw2DRectangle(black, core::rect<s32>(0, vp.LowerRightCorner.Y, (s32)sz.Width, (s32)sz.Height));
        }
        if (vp.UpperLeftCorner.X > 0) // pillarbox
        {
            driver->draw2DRectangle(black, core::rect<s32>(0, vp.UpperLeftCorner.Y, vp.UpperLeftCorner.X, vp.LowerRightCorner.Y));
            driver->draw2DRectangle(black, core::rect<s32>(vp.LowerRightCorner.X, vp.UpperLeftCorner.Y, (s32)sz.Width, vp.LowerRightCorner.Y));
        }

        driver->endScene();
    }
    return exitState;
}
