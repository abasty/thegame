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
	if (Engine->Level)
		delete Engine->Level;
	Engine->Level = this;

	SkyBox = 0;
	Background = video::SColor(255, 180, 180, 180);
	odeWorldID = 0;
	odeSpaceID = 0;
	odeHitboxesSpaceID = 0;
	odeContactGroupID = 0;
}

CLevel::~CLevel()
{
	// remove entities
	for(list<CEntity*>::Iterator currentEntity = Entities.begin(); currentEntity != Entities.end(); )
	{
		list<CEntity*>::Iterator next = currentEntity + 1;
		delete *currentEntity;
		currentEntity = next;
	}
	Entities.clear();

	// TODO: Try to move Engine code in CEngine (Engine->clearLevel())
	Engine->Smgr->clear();
	Engine->Smgr->getMeshCache()->clear();
	Engine->Env->clear();
	const video::SMaterial m;
	Engine->Driver->setMaterial(m);
	Engine->Driver->removeAllTextures();
	Engine->Driver->removeAllHardwareBuffers();
	Engine->Sound->removeAllSoundSources();
	AnimatedModels.clear();

	if(odeHitboxesSpaceID)
		dSpaceDestroy(odeHitboxesSpaceID);
	if(odeSpaceID)
		dSpaceDestroy(odeSpaceID);
	if(odeWorldID)
		dWorldDestroy(odeWorldID);
	if (odeContactGroupID)
		dJointGroupDestroy(odeContactGroupID);
	Engine->Level = 0;
}
void CLevel::nearCallback(void *data, dGeomID o1, dGeomID o2)
{
	dBodyID b1 = dGeomGetBody(o1);
	dBodyID b2 = dGeomGetBody(o2);
	dContact contacts[MaxContacts];
	// colliding two non-space geoms, so generate contact
	// points between o1 and o2
	for(int i = 0; i < MaxContacts; i++)
	{
		contacts[i].surface.mode = dContactBounce;
		contacts[i].surface.mu = dInfinity;
		contacts[i].surface.bounce = 0.1;
		contacts[i].surface.bounce_vel = 0.1;
	}
	int num_contacts = dCollide(o1, o2, MaxContacts, &contacts[0].geom, sizeof(contacts[0]));
	// add these contacts points to the simulation
	if (odeContactGroupID)
	{
		for(int i = 0; i < num_contacts; i++)
		{
			dJointID c = dJointCreateContact(odeWorldID, odeContactGroupID, &contacts[i]);
			dJointAttach(c, b1, b2);
		}
	}

	// TODO: Maybe call collision() for each contact point ? Pass the contacts array to the collision method.
	if (num_contacts)
	{
		CEntity* m1 = (CEntity*) dGeomGetData(o1);
		CEntity* m2 = (CEntity*) dGeomGetData(o2);
		if (m1)
			m1->collision(m2);
		if (m2)
			m2->collision(m1);
	}
}

void CLevel::staticNearCallback(void *data, dGeomID o1, dGeomID o2)
{
	Engine->Level->nearCallback(data, o1, o2);
}

void CLevel::step(u32 t)
{
	if (Engine->Timer->isStopped())
		return;

	//	Engine->Device->getLogger()->log("tototototot", ELL_WARNING);

	stepEntities(t);
	deleteAndAddMarkedEntities();

	if (odeSpaceID)
	{
		// collide all crates together and apply collision forces to them
		dSpaceCollide(odeSpaceID, 0, &staticNearCallback);
	}

	// For entities that do not use ODE
	collideEntities(t);

	if (odeWorldID)
	{
		// simulation step
		dWorldQuickStep(odeWorldID, Engine->dt_s * Engine->Timer->getSpeed());
	}

	if (odeContactGroupID)
	{
		dJointGroupEmpty(odeContactGroupID);
	}

	updateEntitiesFromBodies();
	Engine->updateBones();
	Engine->updateGeoms();

	if(odeHitboxesSpaceID)
	{
		dSpaceCollide(odeHitboxesSpaceID, 0, &CEngine::hitboxesCallback);
	}

	/*	if(odeWorldID)
		dWorldQuickStep(odeWorldID, Engine->dt_s * Engine->Timer->getSpeed());

	updateEntitiesFromBodies();
	Engine->updateBones();
	Engine->updateGeoms();

	if(odeHitboxesSpaceID)
		dSpaceCollide(odeHitboxesSpaceID, 0, &CEngine::hitboxesCallback);
	 */
}
void CLevel::draw()
{
	Engine->Smgr->drawAll();
	if(Engine->Font){
		core::stringw str(L"FPS: ");
		str.append(core::stringw(Engine->Driver->getFPS()));
		str += L" Tris: ";
		str.append(core::stringw(Engine->Driver->getPrimitiveCountDrawn()));
		Engine->Font->draw(str.c_str(), core::rect<s32>(0, 100, 300, 50), video::SColor(255, 0, 0, 255));
	}
}

CEntity *CLevel::markForAddEntity(CEntity *anEntity)
{
	if (anEntity->node)
		anEntity->node->setUserData(anEntity);
	_addedEntities.push_back(anEntity);
	return anEntity;
}

void CLevel::deleteAndAddMarkedEntities()
{
	for(list<CEntity*>::Iterator nextEntity = Entities.begin(); nextEntity != Entities.end(); )
	{
		list<CEntity*>::Iterator currentEntity = nextEntity;
		nextEntity++;

		if ((*currentEntity)->isMarkedForRemoval())
		{
			delete *currentEntity;
			Entities.erase(currentEntity);
		}
	}

	for(list<CEntity*>::Iterator currentEntity = _addedEntities.begin(); currentEntity != _addedEntities.end(); currentEntity++)
		Entities.push_back(*currentEntity);

	_addedEntities.clear();
}

void CLevel::stepEntities(u32 t)
{
	for(list<CEntity*>::Iterator currentEntity = Entities.begin(); currentEntity != Entities.end(); currentEntity++)
		(*currentEntity)->step(t);
}

void CLevel::collideEntities(u32 t)
{
	CEntity* e;

	for(list<CEntity*>::Iterator currentEntity = Entities.begin(); currentEntity != Entities.end(); currentEntity++)
	{
		e = (*currentEntity)->collide(t);
		if (e)
		{
			(*currentEntity)->collision(e);
			e->collision(*currentEntity);
		}
	}
}

// apply bodies position / rotation to irrlicht associated nodes
void CLevel::updateEntitiesFromBodies(void)
{
	core::list<CEntity*>::Iterator iter;
	for(iter = Entities.begin(); iter != Entities.end(); iter++)
		if ((*iter)->bodyID)
			(*iter)->updateNodeFromPhysics();
}

// clear irrlicht caches
// irrlicht bug see http://irrlicht.sourceforge.net/phpBB2/viewtopic.php?t=32865&highlight=removealltextures
// clear irrklang caches
// Clear related data structures
//EntitiesWithBodies.clear();
//	Geoms.clear();
// Here is game logic...
// Run ODE integrator (i.e. move ODE bodies) and update irrlicht nodes (+ associated ODE geometries or done in updateGeoms?)
// Update irrlicht nodes from bodies. Also update geometries associated with bodies
// Update bones in irrlicht nodes
// Update geometries associated with irrlicth nodes and bones
// Env->drawAll();

}
