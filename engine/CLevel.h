//
// C++ Interface: CLevel
//
// Description:
//
//
// Author: Alain Basty <alain.basty@free.fr>, (C) 2009
//
// Copyright: See COPYING file that comes with this distribution
//
//
#ifndef CLEVEL_H_
#define CLEVEL_H_

#include "irrlicht.h"
#include "CEntity.h"
#include "ode/ode.h"

using namespace irr;
using namespace irr::core;

namespace d3
{

class CLevel
{
public:
	video::SColor Background;
	scene::ISceneNode* SkyBox;
	list<CEntity*> Entities;
	list<scene::IAnimatedMeshSceneNode*> AnimatedModels;
	dWorldID PhysicsWorldID;
	dSpaceID PhysicsSpaceID;
	dSpaceID PhysicsHitboxesSpaceID;
	bool isRunning;

	CLevel();
	virtual ~CLevel();

	// default methos to handle collision from ODE
	static void staticNearCallback(void *data, dGeomID o1, dGeomID o2);
	virtual void nearCallback(void *data, dGeomID o1, dGeomID o2);

	// Level related methods
	virtual bool event(const SEvent& event);
	virtual void step(u32 t);
	virtual void draw();
	virtual void stop();

	// Entity related methods
	CEntity* addEntity(CEntity* anEntity);
	void eraseEntity(CEntity* anEntity);
	void purgeEntities();
	void stepEntities(u32 t);
	void updateEntitiesFromBodies(void);
};

}

#endif /*CLEVEL_H_*/
