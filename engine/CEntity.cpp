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

CEntity::CEntity() : node(0), bodyID(0), geomID(0), removeFlag(false)
{
}

CEntity::~CEntity()
{
	if (geomID)
		dGeomDestroy(geomID);
	if (bodyID)
		dBodyDestroy(bodyID);

	Engine->Level->eraseEntity(this);
}

void CEntity::addBody(const dMass *mass)
{
	// create the ODE body
	bodyID = dBodyCreate(Engine->Level->PhysicsWorldID);
	
	// Set body position from irrlicht node.
	// TODO: This is ok for top level nodes => only top level nodes can have bodies...
	const core::vector3df position = node->getPosition();
	dBodySetPosition(bodyID, (dReal) position.X, (dReal) position.Y, (dReal) position.Z);

	// Set body rotation from irrlicht node.
	core::quaternion irrQuaternion(node->getRotation() * core::DEGTORAD);
	dQuaternion odeQuaternion = { irrQuaternion.W, irrQuaternion.X, irrQuaternion.Y, irrQuaternion.Z };
	dBodySetQuaternion(bodyID, odeQuaternion);

	// Set body default mass from BBox and default weight
	dBodySetMass(bodyID, mass);

	// Set body data to a pointer to the irrlicht node
	dBodySetData(bodyID, (void*) this);

	// Add the body to the list of bodies to manage
	//Engine->Level->EntitiesWithBodies.push_back(this);
}

void CEntity::addBBoxPhysics(dSpaceID space, dReal total_mass, bool linked, ISceneNode* sceneNode)
{
	if (!sceneNode)
		sceneNode = node;

	sceneNode->updateAbsolutePosition();

	const core::vector3df boundingBoxExtent = sceneNode->getTransformedBoundingBox().getExtent();

	if (space)
	{
		geomID = dCreateBox(space, (dReal) boundingBoxExtent.X, (dReal) boundingBoxExtent.Y, (dReal) boundingBoxExtent.Z);
		dGeomSetData(geomID, (void*) this);
	}
		
	if (total_mass)
	{
		dMass mass;
		dMassSetBoxTotal(&mass, total_mass, (dReal) boundingBoxExtent.X, (dReal) boundingBoxExtent.Y, (dReal) boundingBoxExtent.Z);
		addBody(&mass);
	}

	if (geomID && bodyID && linked)
	{
		dGeomSetBody(geomID, bodyID);
	}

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

}
