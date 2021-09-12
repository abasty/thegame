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
    target = position + vector3df(-50, -100, 10);

    // Define node physics
    velocity = vector3df(0.0, 0.0, 0.0);
    // angular_velocity = vector3df(0.0, 0.0, 25.0); // Z OK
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
    // Given the target, compute the Y velocity

    // // v is the vector from node to target
    // vector3df v(target - node->getAbsolutePosition());
    // // u is the forward vector
    // vector3df u(0, 0, 1); // look forward node relative
    // matrix4 m;
    // m.setRotationDegrees(node->getRotation()); // get the rotation matrix of the node
    // m.transformVect(u);                        // look forward after applying the node rotation matrix

    // // We have the two vectors u and v. We need to know the Euler angles angle between them
    // /*matrix4 m;
    // m.setRotationDegrees(node->getAbsoluteTransformation().getRotationDegrees());
    // m.inverseRotateVect(v);
    // f32 angleY = copysignf(acosf(v.Z / sqrtf(v.X * v.X + v.Z * v.Z)) * RADTODEG, v.X);
    // f32 angleX = copysignf(acosf(v.Z / sqrtf(v.Y * v.Y + v.Z * v.Z)) * RADTODEG, v.Y);
    // if (isnan(angleY))
    //     angleY = 0.0f;
    // if (isnan(angleX))
    //     angleX = 0.0f;*/

    // stringc tmp = stringc(v.X) + ", " + stringc(v.Y) + ", " + stringc(v.Z);
    // Engine->Device->getLogger()->log(tmp.c_str(), ELL_WARNING);

    // if (v.X != 0)
    // {
    //     angular_velocity = vector3df(0.0, 25.0, 0.0);
    // }

    // Ici on va calculer la vitesse pour le step en cours
    // vector3df dP = target - node->getAbsolutePosition();
    // stringc tmp = stringc(dP.X) + ", " + stringc(dP.Y) + ", " + stringc(dP.Z);
    // Engine->Device->getLogger()->log(tmp.c_str(), ELL_WARNING);
    // velocity = dP.normalize() * 5.0;
}

CEntity *CSpaceship::collide(u32 t)
{
    // Engine->Device->getLogger()->log("### CSpaceship::collide");
    return 0;
}

void CSpaceship::step(u32 t)
{
    // TODO:
    // 1. Reach a point: smooth target the point, go to the point Je suis dans
    //    le plan de mon vaisseau, je vise le point, je ne peux avancer que
    //    droit vers là où je vise
    // 2. Make the ship to orbit around a point: this gives the "up vector"
    if (last_t != 0)
    {
        // The delta time with the last step
        f64 dt = (t - last_t) / 1000.0;

        // The position of the node
        vector3df p = node->getPosition();

        // The delta position between current and target position
        vector3df dp = target - p;

        // The normalized vector between the current and target position
        vector3df dpn = dp;
        dpn.normalize();

        // stringc tmp = stringc(dp.X) + ", " + stringc(dp.Y) + ", " + stringc(dp.Z);
        // Engine->Device->getLogger()->log(tmp.c_str(), ELL_WARNING);
        // tmp = stringc(dpn.X) + ", " + stringc(dpn.Y) + ", " + stringc(dpn.Z);
        // Engine->Device->getLogger()->log(tmp.c_str(), ELL_WARNING);

        // The velocity of the ship in all directions in unit/s. For now a
        // constant, it should be a curve depending on the distance and the
        // acceleration capabilities of the ship
        const f64 max_velocity = 10.0;

        // The maximum velocity integrated against time
        f64 max_velocity_dt = max_velocity * dt;

        // The new relative position of the ship, applying the velocity to the
        // normalized direction vector, integrated against time
        vector3df np = dpn * max_velocity_dt;

        // For each axe, we check that the new relative position does not
        // overflow the targeted one. If we overflow, we fallback to the real
        // relative position
        if (abs(dp.X) < max_velocity_dt || np.X / dpn.X > 1)
            np.X = dp.X;
        if (abs(dp.Y) < max_velocity_dt || np.Y / dpn.Y > 1)
            np.Y = dp.Y;
        if (abs(dp.Z) < max_velocity_dt || np.Z / dpn.Z > 1)
            np.Z = dp.Z;

        // Finally, we add the new relative position to the current position
        node->setPosition(p + np);

        // TODO: Ship rotation is dependant of the current position changes
        node->setRotation(node->getRotation() + angular_velocity * dt);
    }
    last_t = t;
}

void CSpaceship::collision(CEntity *e)
{
    // Engine->Device->getLogger()->log("### CSpaceship::collision");
}
