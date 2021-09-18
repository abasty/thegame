//
// C++ Interface: CEntity
//
// Description:
//
//
// Author: Alain Basty <alain.basty@free.fr>, (C) 2009
//
// Copyright: See COPYING file that comes with this distribution
//
//

#ifndef CENTITY_H_
#define CENTITY_H_

#include "irrlicht.h"
#include "ode/ode.h"

#include "IStepable.h"
#include "CLink.h"

using namespace irr;
using namespace irr::core;
using namespace irr::scene;

namespace d3
{

class CEntity : implements IStepable, public CAnchor
{
private:
    bool _markedForRemoval;

public:

    enum E_COLLISION_FEEDBACK {
        ECF_ACTIVE,					// Link geometry and body
        ECF_INACTIVE				// Do not link geometry and body
    };

    ISceneNode* node;
    dBodyID bodyID;
    dGeomID geomID;

    CEntity();
    virtual ~CEntity();

    void recurseUpdateAbsolutePosition(ISceneNode* currentNode);

    // ODE interface
    void addBodyAndGeom(dSpaceID space, dReal total_mass, E_COLLISION_FEEDBACK collisionFeedback, ISceneNode* sceneNode = 0);
    void addBodyAndGeom(dReal total_mass, E_COLLISION_FEEDBACK collisionFeedback, ISceneNode* sceneNode = 0);
    void updateNodeFromPhysics();
    void updateGeomFromNode();

    // Removal related utilities
    void markForRemoval();
    bool isMarkedForRemoval();

    virtual u32 getType() = 0;
    virtual u32 getNodeID() = 0;

    // Physics
    // From IStepable
    // virtual void step(irr::u32 t) = 0;
    virtual void beforeStep(u32 t) = 0;
    virtual CEntity* collide(u32 t) = 0;
    virtual void collision(CEntity* e) = 0;
};

}

#endif /*CENTITY_H_*/
