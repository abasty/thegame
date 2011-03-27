//
// C++ Implementation: CEntity
//
// Description:
//
//
// Author: Alain Basty <alain.basty@free.fr>, (C) 2009
//
// Copyright: See COPYING file that comes with this distribution
//
//

#include "CEngine.h"
#include "CEntity.h"

namespace d3
{

CEntity::CEntity() : markedForRemoval(false), node(0), bodyID(0), geomID(0)
{
}

CEntity::~CEntity()
{
	if (geomID)
		dGeomDestroy(geomID);
	if (bodyID)
		dBodyDestroy(bodyID);
}

void CEntity::addBody(const dMass *mass, ISceneNode* sceneNode)
{
	// create the ODE body
	bodyID = dBodyCreate(Engine->Level->odeWorldID);
	
	// Set body position from irrlicht node.
	const core::vector3df position = sceneNode->getAbsolutePosition();
	dBodySetPosition(bodyID, (dReal) position.X, (dReal) position.Y, (dReal) position.Z);

	// Set body rotation from irrlicht node.
	core::quaternion irrQuaternion(sceneNode->getAbsoluteTransformation().getRotationDegrees() * core::DEGTORAD);
	dQuaternion odeQuaternion = { irrQuaternion.W, irrQuaternion.X, irrQuaternion.Y, irrQuaternion.Z };
	dBodySetQuaternion(bodyID, odeQuaternion);

	// Set body default mass from BBox and default weight
	dBodySetMass(bodyID, mass);

	// Set body data to a pointer to the irrlicht node
	dBodySetData(bodyID, (void*) this);

	// Add the body to the list of bodies to manage
	//Engine->Level->EntitiesWithBodies.push_back(this);
}

void CEntity::addBodyAndGeom(dSpaceID space, dReal total_mass, E_COLLISION_FEEDBACK collisionFeedback, ISceneNode* sceneNode)
{
	// The node to attach physics to
	if (!sceneNode)
		sceneNode = node;

	// update the node
	sceneNode->updateAbsolutePosition();

	// get the bounding box of the node
	const core::vector3df boundingBoxExtent = sceneNode->getTransformedBoundingBox().getExtent();

	// If we want a geometry to manage collisions, then add it
	if (space)
	{
		geomID = dCreateBox(space, (dReal) boundingBoxExtent.X, (dReal) boundingBoxExtent.Y, (dReal) boundingBoxExtent.Z);
		dGeomSetData(geomID, (void*) this);
	}

	// if the entity has a mass then create a body to manage velocity, forces, etc.
	if (total_mass > 0)
	{
		dMass mass;
		dMassSetBoxTotal(&mass, total_mass, (dReal) boundingBoxExtent.X, (dReal) boundingBoxExtent.Y, (dReal) boundingBoxExtent.Z);
		addBody(&mass, sceneNode);
	}

	// if we want that geometry collisions to impact forces, then link geometry and body
	if (geomID && bodyID && collisionFeedback == ECF_ACTIVE)
	{
		dGeomSetBody(geomID, bodyID);
	}

}

void CEntity::addBodyAndGeom(dReal total_mass, E_COLLISION_FEEDBACK collisionFeedback, ISceneNode* sceneNode)
{
	addBodyAndGeom(Engine->Level->odeSpaceID, total_mass, collisionFeedback, sceneNode);
}

void CEntity::updateNodeFromPhysics()
{
	const dReal* odeVector;
	core::vector3df rotation;

	// apply position
	odeVector = dBodyGetPosition(bodyID);
	node->setPosition(core::vector3df((f32) odeVector[0], (f32) odeVector[1], (f32) odeVector[2]));

	// apply rotation
	odeVector = dBodyGetQuaternion(bodyID);
	core::quaternion(odeVector[1], odeVector[2], odeVector[3], odeVector[0]).toEuler(rotation);
	rotation *= core::RADTODEG;
	node->setRotation(rotation);

	node->updateAbsolutePosition();
}

void CEntity::updateGeomFromNode()
{
	const core::vector3df position = node->getPosition();
	dGeomSetPosition(geomID, (dReal) position.X, (dReal) position.Y, (dReal) position.Z);

	// Set body rotation from irrlicht node.
	core::quaternion irrQuaternion(node->getRotation() * core::DEGTORAD);
	dQuaternion odeQuaternion = { irrQuaternion.W, irrQuaternion.X, irrQuaternion.Y, irrQuaternion.Z };
	dGeomSetQuaternion(geomID, odeQuaternion);
}

void CEntity::markForRemoval()
{
	markedForRemoval = true;
}

bool CEntity::isMarkedForRemoval()
{
	return markedForRemoval;
}


}
