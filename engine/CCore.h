//
// C++ Interface: CD3Core
//
// Description:
//
//
// Author: Alain Basty,,, <alain.basty@free.fr>, (C) 2008
//
// Copyright: See COPYING file that comes with this distribution
//
//
#ifndef CD3CORE_H
#define CD3CORE_H

/**
	@author Alain Basty,,, <alain.basty@free.fr>
*/

#include "irrlicht.h"
#include "ode/ode.h"

using namespace irr;
using namespace irr::core;

namespace d3 {

//class CPhysicsSceneNode;

class CCore
{
	public:
		irr::IrrlichtDevice *Device;
		irr::scene::ISceneNode* SkyBox;
		irr::video::IVideoDriver* Driver;
		irr::scene::ISceneManager* Smgr;
		irr::gui::IGUIEnvironment* Env;
		irr::ITimer* Timer;
		irr::io::IFileSystem* FileSystem;
		irr::scene::IAnimatedMeshSceneNode* LastLoadedModel;
		irr::core::list<dBodyID> Bodies;
		irr::core::list<irr::scene::IAnimatedMeshSceneNode*> AnimatedModels;
//		irr::core::list<CPhysicsSceneNode*> Geoms;
		irr::scene::IAnimationEndCallBack* AnimationEndCallBack;
		irr::video::SColor Background;
		gui::IGUIFont* Font;
		dWorldID PhysicsWorldID;
		dSpaceID PhysicsHitboxesSpaceID;
		u32 FrameNextTime;
		u32 FrameDeltaTimeMs;
		dReal FrameDeltaTimeS;
		bool IntegratorHasRun;
		int Width;
		int Height;

		CCore(int argc, char* argv[]);
		~CCore();
		void run();
				
		void* mediaLoad(const irr::c8* fn);
		
		int ArgC;
		char** ArgV;
		
		virtual void init(u32 t);
		virtual void step(u32 t);
		virtual void draw();
		virtual bool event(const SEvent& event);
		void updateNodes(void);
		void updateBones(void);
		void updateGeoms(void);
		static void hitboxesCallback(void *data, dGeomID o1, dGeomID o2);
		s32 random();
		s32 random(s32 n);

private:
		u32 m_w;
		u32 m_z;
};

}

extern d3::CCore *D3;

#endif
