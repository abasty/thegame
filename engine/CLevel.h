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
#include "ode/ode.h"

#include "CEntity.h"
#include "IStepable.h"

using namespace irr;
using namespace irr::core;

namespace d3
{

    class CLevel : implements IStepable
    {
    private:
        list<CEntity *> Entities;
        list<CEntity *> _addedEntities;

        // default methods to handle collision from ODE
        static const int MaxContacts = 1;
        static void staticNearCallback(void *data, dGeomID o1, dGeomID o2);
        virtual void nearCallback(void *data, dGeomID o1, dGeomID o2);

        void beforeStepEntities(u32 t);
        void collideEntities(u32 t);
        void stepEntities(u32 t);
        void updateEntitiesFromBodies(void);
        void deleteAndAddMarkedEntities();
        void updateBones(void);
        void updateGeoms(void);
        static void hitboxesCallback(void *data, dGeomID o1, dGeomID o2);

    public:
        video::SColor Background;
        scene::ISceneNode *SkyBox;
        list<scene::IAnimatedMeshSceneNode *> AnimatedModels;
        dWorldID odeWorldID;
        dSpaceID odeSpaceID;
        dSpaceID odeHitboxesSpaceID;
        dJointGroupID odeContactGroupID;

        CLevel();
        virtual ~CLevel();

        // Level related methods
        virtual void step(u32 t);
        virtual void draw();

        // Entity related methods
        CEntity *markForAddEntity(CEntity *anEntity);
        CEntity *getEntityFromNode(ISceneNode *node);
        CEntity* getEntityFromRay(const line3d<f32> &ray, const s32 id);
    };

}

#endif /*CLEVEL_H_*/
