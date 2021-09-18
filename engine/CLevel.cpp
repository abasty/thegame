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
        for (list<CEntity *>::Iterator currentEntity = Entities.begin(); currentEntity != Entities.end();)
        {
            list<CEntity *>::Iterator next = currentEntity + 1;
            delete *currentEntity;
            currentEntity = next;
        }
        Entities.clear();

        // TODO: Try to move Engine code in CEngine (Engine->clearLevel())
        Engine->scene->clear();
        Engine->scene->getMeshCache()->clear();
        Engine->gui->clear();
        const video::SMaterial m;
        Engine->driver->setMaterial(m);
        Engine->driver->removeAllTextures();
        Engine->driver->removeAllHardwareBuffers();
        Engine->sound->removeAllSoundSources();
        AnimatedModels.clear();

        if (odeHitboxesSpaceID)
            dSpaceDestroy(odeHitboxesSpaceID);
        if (odeSpaceID)
            dSpaceDestroy(odeSpaceID);
        if (odeWorldID)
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
        for (int i = 0; i < MaxContacts; i++)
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
            for (int i = 0; i < num_contacts; i++)
            {
                dJointID c = dJointCreateContact(odeWorldID, odeContactGroupID, &contacts[i]);
                dJointAttach(c, b1, b2);
            }
        }

        // TODO: Maybe call collision() for each contact point ? Pass the contacts array to the collision method.
        if (num_contacts)
        {
            CEntity *m1 = (CEntity *)dGeomGetData(o1);
            CEntity *m2 = (CEntity *)dGeomGetData(o2);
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

        beforeStepEntities(t);

        // collide ODE entities
        if (odeSpaceID)
        {
            // collide all crates together and apply collision forces to them
            dSpaceCollide(odeSpaceID, 0, &staticNearCallback);
        }

        // TODO: not sure we need another space
        if (odeHitboxesSpaceID)
        {
            dSpaceCollide(odeHitboxesSpaceID, 0, &CEngine::hitboxesCallback);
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

        // Update irrlicht nodes after physics
        updateEntitiesFromBodies();
        Engine->updateBones();
        Engine->updateGeoms();
        stepEntities(t);

        deleteAndAddMarkedEntities();
    }

    void CLevel::draw()
    {
        Engine->scene->drawAll();
        if (Engine->Font)
        {
            core::stringw str(L"FPS: ");
            str.append(core::stringw(Engine->driver->getFPS()));
            str += L" Tris: ";
            str.append(core::stringw(Engine->driver->getPrimitiveCountDrawn()));
            Engine->Font->draw(str.c_str(), core::rect<s32>(0, 100, 300, 50), video::SColor(255, 0, 0, 255));
        }
    }

    CEntity *CLevel::markForAddEntity(CEntity *anEntity)
    {
        _addedEntities.push_back(anEntity);
        return anEntity;
    }

    CEntity *CLevel::getEntityFromNode(ISceneNode *node)
    {
        for (list<CEntity *>::Iterator currentEntity = Entities.begin(); currentEntity != Entities.end(); currentEntity++)
            if ((*currentEntity)->node == node)
                return *currentEntity;
        return 0;
    }

    void CLevel::deleteAndAddMarkedEntities()
    {
        for (list<CEntity *>::Iterator nextEntity = Entities.begin(); nextEntity != Entities.end();)
        {
            list<CEntity *>::Iterator currentEntity = nextEntity;
            nextEntity++;

            if ((*currentEntity)->isMarkedForRemoval())
            {
                delete *currentEntity;
                Entities.erase(currentEntity);
            }
        }

        for (list<CEntity *>::Iterator currentEntity = _addedEntities.begin(); currentEntity != _addedEntities.end(); currentEntity++)
            Entities.push_back(*currentEntity);

        _addedEntities.clear();
    }

    void CLevel::beforeStepEntities(u32 t)
    {
        for (list<CEntity *>::Iterator currentEntity = Entities.begin(); currentEntity != Entities.end(); currentEntity++)
            (*currentEntity)->beforeStep(t);
    }

    void CLevel::stepEntities(u32 t)
    {
        for (list<CEntity *>::Iterator currentEntity = Entities.begin(); currentEntity != Entities.end(); currentEntity++)
            (*currentEntity)->step(t);
    }

    void CLevel::collideEntities(u32 t)
    {
        CEntity *e;

        for (list<CEntity *>::Iterator currentEntity = Entities.begin(); currentEntity != Entities.end(); currentEntity++)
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
        core::list<CEntity *>::Iterator iter;
        for (iter = Entities.begin(); iter != Entities.end(); iter++)
            if ((*iter)->bodyID)
                (*iter)->updateNodeFromPhysics();
    }

}
