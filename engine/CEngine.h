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

using namespace irr;
using namespace irr::core;
using namespace irrklang;

namespace d3 {

//class CPhysicsSceneNode;

class CEngine
{
	private:
		  
	public:
		list<IEventSensible*> EventSensibleList;
		ISoundEngine* Sound;
		IrrlichtDevice *Device;
		video::IVideoDriver* Driver;
		scene::ISceneManager* Smgr;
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
		bool isRunning;

		CLevel* Level;
		
		CEngine(int argc, char* argv[]);
		virtual ~CEngine();
				
		void* mediaLoad(const c8* fn);
		
		int ArgC;
		char** ArgV;
		
		virtual bool event(const SEvent& event);
		void start();
		void stop();
		
		void updateEntitiesFromBodies(void);
		void updateBones(void);
		void updateGeoms(void);
		static void hitboxesCallback(void *data, dGeomID o1, dGeomID o2);
};

}

extern d3::CEngine *Engine;

#endif /*CENGINE_H_*/
