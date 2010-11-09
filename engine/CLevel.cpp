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

//		list<CPhysicsSceneNode*> Geoms;
//		list<CPhysicsSceneNode*> Geoms;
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

        if(PhysicsHitboxesSpaceID)
            dSpaceDestroy(PhysicsHitboxesSpaceID);
        if(PhysicsSpaceID)
            dSpaceDestroy(PhysicsSpaceID);
        if(PhysicsWorldID)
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

    bool CLevel::event(const SEvent & event)
    {
        return false;
    }

    void CLevel::step(u32 t)
    {
    	if (Engine->Timer->isStopped())
    		return;

        if(PhysicsWorldID)
            dWorldQuickStep(PhysicsWorldID, Engine->dt_s * Engine->Timer->getSpeed());

        updateEntitiesFromBodies();
        Engine->updateBones();
        Engine->updateGeoms();

        if(PhysicsHitboxesSpaceID)
            dSpaceCollide(PhysicsHitboxesSpaceID, 0, &CEngine::hitboxesCallback);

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

    CEntity *CLevel::addEntity(CEntity *anEntity)
    {
        Entities.push_back(anEntity);
        return anEntity;
    }

    void CLevel::eraseEntity(CEntity *anEntity)
    {
    	for(list<CEntity*>::Iterator currentEntity = Entities.begin(); currentEntity != Entities.end(); currentEntity++)
    	{
    		if (*currentEntity == anEntity)
    		{
    			Entities.erase(currentEntity);
    			break;
    		}
    	}
    }

    void CLevel::purgeEntities()
    {
    	for(list<CEntity*>::Iterator currentEntity = Entities.begin(); currentEntity != Entities.end(); )
    	{
    		list<CEntity*>::Iterator entityToRemove = currentEntity;
    		currentEntity++;

    		if ((*entityToRemove)->removeFlag)
    		{
    			// TODO: Should go to the entity destructor
    			(*entityToRemove)->node->remove();
    			delete *entityToRemove;
    			// The above line assumes an implicit call to the following (commented) line
    			// Entities.erase(entityToRemove);
    		}
    	}
    }

    void CLevel::stepEntities(u32 t)
    {
    	for(list<CEntity*>::Iterator currentEntity = Entities.begin(); currentEntity != Entities.end(); currentEntity++)
    		(*currentEntity)->step(t);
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
// TODO: Collision detection. This will update again irrlicht nodes (avoiding collision, create FX, call collision callbacks, etc)
// Env->drawAll();

}
