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

#include "CLevel.h"
#include "IEventHandler.h"
#include "ILoop.h"

using namespace irr;
using namespace irr::core;
using namespace irrklang;

namespace d3 {

class CEngine : public ILoop
{
    private:
        list<IEventHandler*> eventHandlerList;

    public:
        ISoundEngine* sound;
        IrrlichtDevice *device;
        video::IVideoDriver* driver;
        ISceneManager* scene;
        ISceneCollisionManager* collider;
        gui::IGUIEnvironment* gui;
        gui::IGUIFont* font;
        ITimer* timer;
        io::IFileSystem* fileSystem;
        scene::IAnimationEndCallBack* animationEndCallBack;
        u32 nextFrameTime;
        u32 dt_ms;
        dReal dt_s;
        scene::IAnimatedMeshSceneNode* LastLoadedModel; // TO REMOVE
        int Width;
        int Height;
        CLevel* level;


        CEngine(int argc, char* argv[]);
        virtual ~CEngine();

        void* loadMediaFile(const c8* fn);

        int ArgC;
        char** ArgV;

        // ILoop
        virtual s32 runLoop();
        virtual void exitLoop(s32 status = -1);

        // CEngine
        void registerForEvents(IEventHandler* eventHandler);
        void unRegisterForEvents(IEventHandler* eventHandler);
        bool dispatchEvent(const SEvent& event);

        void runLevel(CLevel* level);
        void exitCurrentLevel();

        void updateBones(void);
        void updateGeoms(void);
        static void hitboxesCallback(void *data, dGeomID o1, dGeomID o2);

        CEntity* getEntityFromRay(const line3d<f32> &ray, const s32 id);

        void say2D(const c8* voice, const c8* textID);
};

}

extern d3::CEngine *Engine;

#endif /*CENGINE_H_*/
