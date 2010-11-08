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
#include "IEventSensible.h"
#include "IRunnable.h"

using namespace irr;
using namespace irr::core;
using namespace irrklang;

namespace d3 {

//class CPhysicsSceneNode;

class CEngine : public IRunnable
{
	private:
		list<IEventSensible*> EventSensibleList;
		  
	public:
		ISoundEngine* Sound;
		IrrlichtDevice *Device;
		video::IVideoDriver* Driver;
		ISceneManager* Smgr;
		ISceneCollisionManager* Collisions;
		gui::IGUIEnvironment* Env;
		gui::IGUIFont* Font;
		ITimer* Timer;
		io::IFileSystem* FileSystem;
		scene::IAnimationEndCallBack* AnimationEndCallBack;
		u32 FrameNextTime;
		u32 dt_ms;
		dReal dt_s;
		scene::IAnimatedMeshSceneNode* LastLoadedModel; // TO REMOVE
		bool IntegratorHasRun;
		int Width;
		int Height;

		CLevel* Level;
		
		CEngine(int argc, char* argv[]);
		virtual ~CEngine();
				
		void* mediaLoad(const c8* fn);
		
		int ArgC;
		char** ArgV;
		
		// IEventSensible
		virtual bool event(const SEvent& event);
		
		// IRunnable
		virtual s32 run();
		virtual void exit(s32 status = -1);

		// CEngine
		void registerForEvents(IEventSensible* eventSensible);
		void unRegisterForEvents(IEventSensible* eventSensible);
		bool doEvents(const SEvent& event);

		void updateBones(void);
		void updateGeoms(void);
		static void hitboxesCallback(void *data, dGeomID o1, dGeomID o2);
};

}

extern d3::CEngine *Engine;

#endif /*CENGINE_H_*/
