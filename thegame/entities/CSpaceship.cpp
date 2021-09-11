/*
 * CSpaceship.cpp
 *
 *  Created on: 27 mars 2011
 *      Author: alain
 */

#include "CSpaceship.h"
#include "CLuaContext.h"

CSpaceship::CSpaceship(const vector3df &position) : CEntity(), healthPoints(100)
{
	// Material TODO: it should be great if we can define a kind of "material
	// definition file" with Lua for example
	//	CLuaContext config("scripts/CSpaceship");
	// Or maybe, understand this error : Could not open material file: barrel.mtl

	IMesh *mesh = Engine->Smgr->getMesh("media/fighter/fighter1.3ds");
	node = Engine->Smgr->addMeshSceneNode(mesh, 0, getNodeID());
	node->setMaterialTexture(0, Engine->Driver->getTexture("media/fighter/psionic.jpg"));
	node->setMaterialType(video::EMT_SOLID);
	node->getMaterial(0).EmissiveColor = irr::video::SColor(255, 255, 255, 255);
	node->setRotation(vector3df(0, 270, 0));

	node->setPosition(position);

	// node->setDebugDataVisible(EDS_BBOX);

	velocity = vector3df(0.0, 0.0, -50.0);
	angular_velocity = vector3df(0.0, 0.0, 25.0); // Z OK
	// angular_velocity = vector3df(25.0, 0.0, 0.0); // Same as Z ???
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
		// Engine->Device->getLogger()->log("### CSpaceship::step");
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
