//
// C++ Implementation: CLevel
//
// Description:
//
//
// Author: Alain Basty <alain.basty@free.fr>, (C) 2009
//
// Copyright: See COPYING file that comes with this distribution
//
//

#include "irrlicht.h"
#include "ode/ode.h"

#include "CEngine.h"
#include "CLevel.h"

using namespace irr;
using namespace irr::core;
using namespace d3;

namespace d3
{

CLevel::CLevel()
{
	Engine->Level = this;
	SkyBox = 0;
	Background = video::SColor(255, 180, 180, 180);
	PhysicsWorldID = 0;
	PhysicsSpaceID = 0;
	PhysicsHitboxesSpaceID = 0;
}

CLevel::~CLevel()
{
	// clear irrlicht caches
	Engine->Smgr->clear();
	Engine->Smgr->getMeshCache()->clear(); 
	Engine->Env->clear(); 
	
	// irrlicht bug see http://irrlicht.sourceforge.net/phpBB2/viewtopic.php?t=32865&highlight=removealltextures
	const video::SMaterial m;
	Engine->Driver->setMaterial(m); 
	Engine->Driver->removeAllTextures();
	
	// clear irrklang caches
	Engine->Sound->removeAllSoundSources(); 
	
	// Clear related data structures
	//EntitiesWithBodies.clear();
	AnimatedModels.clear();
//	Geoms.clear();
	if (PhysicsHitboxesSpaceID)
		dSpaceDestroy(PhysicsHitboxesSpaceID);
	if (PhysicsSpaceID)
		dSpaceDestroy(PhysicsSpaceID);
	if (PhysicsWorldID)
		dWorldDestroy(PhysicsWorldID);
		
	Engine->Level = 0;
}

void CLevel::nearCallback(void *data, dGeomID o1, dGeomID o2)
{
}

void CLevel::staticNearCallback(void *data, dGeomID o1, dGeomID o2)
{
	Engine->Level->nearCallback(data, o1, o2);
}

bool CLevel::event(const SEvent& event)
{
	return false;
}

void CLevel::step(u32 t)
{
	// Here is game logic...
	
	// Run ODE integrator (i.e. move ODE bodies) and update irrlicht nodes (+ associated ODE geometries or done in updateGeoms?)
	if (PhysicsWorldID)
		dWorldQuickStep(PhysicsWorldID, Engine->dt_s * Engine->Timer->getSpeed());
	// Update irrlicht nodes from bodies. Also update geometries associated with bodies
	Engine->updateEntitiesFromBodies();
	
	// Update bones in irrlicht nodes
	Engine->updateBones();
	
	// Update geometries associated with irrlicth nodes and bones
	Engine->updateGeoms();

	// TODO: Collision detection. This will update again irrlicht nodes (avoiding collision, create FX, call collision callbacks, etc)
	if (PhysicsHitboxesSpaceID)
		dSpaceCollide(PhysicsHitboxesSpaceID, 0, &CEngine::hitboxesCallback);
}

void CLevel::draw()
{
	Engine->Smgr->drawAll();
	// Env->drawAll();
	
	if (Engine->Font)
	{
		core::stringw str(L"FPS: ");
		str.append(core::stringw(Engine->Driver->getFPS()));
		str += L" Tris: ";
		str.append(core::stringw(Engine->Driver->getPrimitiveCountDrawn()));
		Engine->Font->draw(str.c_str(), core::rect<s32>(0, 0, 300, 50), video::SColor(255,0,0,255));
	}
}   


}
