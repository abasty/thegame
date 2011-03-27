/*
 * CSpaceship.cpp
 *
 *  Created on: 27 mars 2011
 *      Author: alain
 */

#include "CSpaceship.h"
#include "CLuaContext.h"

CSpaceship::CSpaceship(const vector3df& position) : CEntity(), velocity(50), healthPoints(100)
{
//	CLuaContext config("scripts/CSpaceship");

	_massInKg = 1e+3f;
	_reactorForceInN = _massInKg * 100.0f;		// this will give a 100 m.s-2 acceleration each time applied

	// The entity node defines only the position of the spaceship (empty node)
	node = Engine->Smgr->addEmptySceneNode(0, 0);
	node->setPosition(position);

	// The aim node
	_aimNode = Engine->Smgr->addEmptySceneNode(node, 0);

	// The ship node that defines XY rotation (empty node), i.e the direction
	_shipNodeXY = Engine->Smgr->addEmptySceneNode(node, 0);

	// The ship node that defines defines the BBOX and visual of the ship, also defines the Z rotation
	IMesh* mesh = Engine->Smgr->getMesh("media/sbird/sbird.obj");
/*	matrix4 R, S;
	R.setRotationDegrees(vector3df(0, -180.0, 0.0));
	S.setScale(4.0);
	Engine->Smgr->getMeshManipulator()->transform(mesh, R);
	Engine->Smgr->getMeshManipulator()->transform(mesh, S);*/
	_shipNodeZ = Engine->Smgr->addMeshSceneNode(mesh, _shipNodeXY, getNodeID());
	_shipNodeZ->setMaterialTexture(1, Engine->Driver->getTexture("media/sbird/elian.jpg"));
	_shipNodeZ->setMaterialTexture(0, Engine->Driver->getTexture("media/images/tycho2-polar2.jpeg"));
	_shipNodeZ->setMaterialType(video::EMT_REFLECTION_2_LAYER);

	// go the reverse way
	// FIXME: the physics will not update the right node (ie node in place of  _shipNodeXY and _shipNodeZ)
	// FIXME: There is a design flaw here.
	_shipNodeXY->setRotation(vector3df(0, 90, 0));

	// add a body to manage physics and a geometry to detect collision (but do not interact w/ physics)
	// FIXME: physics will not preserve the ship UP vector
	node->updateAbsolutePosition();
	_shipNodeXY->updateAbsolutePosition();
	_shipNodeZ->updateAbsolutePosition();
	addBodyAndGeom(_massInKg, ECF_ACTIVE, _shipNodeZ);
	dBodySetLinearVel(bodyID, 0, 0, -velocity);

	_rotateSpeedInDegreesByFrame = 120.0f * Engine->dt_s;
}

CSpaceship::~CSpaceship()
{
	node->remove();		// this will also remove all kids nodes
}

void CSpaceship::beforeStep(u32 t)
{
}

void CSpaceship::step(u32 t)
{
}

void CSpaceship::collision(CEntity* e)
{
}


