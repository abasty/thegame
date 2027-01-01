//
// C++ Interface: CEngine
//
// Description:
//
//
// Author: Alain Basty <alain.basty@free.fr>, (C) 2009
//
// Copyright: See COPYING file that comes with this distribution
//
//
#ifndef CENGINE_H_
#define CENGINE_H_

#include "irrlicht.h"
#include "irrKlang.h"
#include "ode/ode.h"
#include <lua.h>

#include "CLevel.h"
#include "IEventHandler.h"

using namespace irr;
using namespace irr::core;
using namespace irrklang;

class CEngine
{
private:
    list<IEventHandler *> eventHandlerList;
    static const s32 KEY_BINDING_NOT_FOUND = -1;

    struct SKeyBinding
    {
        EKEY_CODE    keyCode;
        bool         pressedDown;
        core::stringc action;
    };
    array<SKeyBinding> _keyBindings;
    s32 _keyBindingIndex[KEY_KEY_CODES_COUNT][2];
    bool _keyPressedState[KEY_KEY_CODES_COUNT];
    lua_State *_luaControls;
    void _loadKeyBindings(const c8 *filename);
    void _loadControlsSection(const c8 *sectionName);

    bool _isFullscreen;
    void _setFullscreen(bool fullscreen);

protected:
    bool isRunning;
    s32 exitState;

public:
    ISoundEngine *sound;
    IrrlichtDevice *device;
    video::IVideoDriver *driver;
    ISceneManager *scene;
    ISceneCollisionManager *collider;
    gui::IGUIEnvironment *gui;
    gui::IGUIFont *font;
    ITimer *timer;
    io::IFileSystem *fileSystem;
    u32 nextFrameTime;
    u32 dt_ms;
    dReal dt_s;
    int width;
    int height;
    CLevel *level;

    CEngine(int argc, char *argv[]);
    virtual ~CEngine();

    void enterLevel(CLevel *level);
    void exitLevel();
    // Un pas de simulation du niveau courant (appelé par enterLoop).
    void stepSimulation();
    virtual s32 enterLoop();
    virtual void exitLoop(s32 status = -1);

    void registerForEvents(IEventHandler *eventHandler);
    void unRegisterForEvents(IEventHandler *eventHandler);
    bool dispatchEvent(const SEvent &event);
    core::stringc getActionName(const SEvent &event) const;
    void clearControlsConfig();
    void loadControlsSection(const c8 *sectionName);

    void say2D(const c8 *voice, const c8 *textID);

    // Returns the largest 16:9 rect centred in the current window.
    core::rect<s32> getViewport() const;

    bool isFullscreen() const { return _isFullscreen; }
    // Bascule le plein écran de la fenêtre (Linux/X11, rendu OpenGL).
    void toggleFullscreen();
};

extern CEngine *Engine;

#endif /*CENGINE_H_*/
