/*
 * CSpaceship.cpp
 *
 *  Created on: 27 mars 2011
 *      Author: alain
 */

#include "CSpaceship.h"
#include "CLuaContext.h"

bool CSpaceship::meshRotationDone = false;

CSpaceship::CSpaceship(const vector3df &position) : CEntity(), healthPoints(100)
{
    // Material TODO: it should be great if we can define a kind of "material
    // definition file" with Lua for example
    //	CLuaContext config("scripts/CSpaceship");
    // Or maybe, understand this error : Could not open material file: barrel.mtl

    IMesh *mesh = Engine->Smgr->getMesh("media/fighter/fighter1.3ds");
    // Use mesh manipulator to rotate the mesh (and not the node). This can be
    // done in a 3D modeler as well. The idea is to align model with irrLicht
    // coordonitate system. It must be done only once.
    if (!meshRotationDone)
    {
        meshRotationDone = true;
        matrix4 m;
        m.setRotationDegrees(vector3df(0, 90, 0));
        Engine->Smgr->getMeshManipulator()->transform(mesh, m);
    }

    // Add node to the scene
    node = Engine->Smgr->addMeshSceneNode(mesh, 0, getNodeID());

    // Apply material to the node
    node->setMaterialTexture(0, Engine->Driver->getTexture("media/fighter/psionic.jpg"));
    node->setMaterialFlag(EMF_LIGHTING, false);
    node->setDebugDataVisible(EDS_BBOX);

    // Define node initial position
    node->setPosition(position);

    // Define node physics
    velocity = vector3df(0.0, 0.0, 50.0);
    angular_velocity = vector3df(0.0, 0.0, 25.0); // Z OK
    // angular_velocity = vector3df(25.0, 0.0, 0.0); // X OK
    // angular_velocity = vector3df(0.0, 25.0, 0.0); // Y OK
    last_t = 0;
}

CSpaceship::~CSpaceship()
{
    node->remove();
}

// Physics

// Things are running this way:
// CSpaceship::beforeStep
// CSpaceship::collide
// CSpaceship::step

void CSpaceship::beforeStep(u32 t)
{
    // Engine->Device->getLogger()->log("### CSpaceship::beforeStep");
}

void CSpaceship::step(u32 t)
{
    if (last_t != 0)
    {
        f64 dt = (t - last_t) / 1000.0;
        node->setPosition(node->getPosition() + velocity * dt);
        node->setRotation(node->getRotation() + angular_velocity * dt);
    }
    last_t = t;
}

CEntity *CSpaceship::collide(u32 t)
{
    // Engine->Device->getLogger()->log("### CSpaceship::collide");
    return 0;
}

void CSpaceship::collision(CEntity *e)
{
    // Engine->Device->getLogger()->log("### CSpaceship::collision");
}
