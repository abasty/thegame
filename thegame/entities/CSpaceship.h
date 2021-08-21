/*
 * CSpaceship.h
 *
 *  Created on: 27 mars 2011
 *      Author: alain
 */

#ifndef CSPACESHIP_H_
#define CSPACESHIP_H_

#include "irrlicht.h"

#include "IEventHandler.h"
#include "CEngine.h"
#include "CEntity.h"

#include "CGame.h"

using namespace irr;
using namespace irr::core;
using namespace irr::scene;
using namespace irr::video;
using namespace d3;

class CSpaceship : public CEntity
{
private:
	// Physics data
	f32 _massInKg;
	f32 _reactorForceInN;
	f32 _rotateSpeedInDegreesByFrame;
	dJointID _reactorZ;
	dJointID _reactorXY;
	dJointID _gyroscope;

	// Scene graph
	/*	ISceneNode* _aimNode;					// The aim node that defines the rotation of the aim (empty node)
	ISceneNode* _shipNodeXY;				// The ship node that defines XY rotation (empty node), i.e the direction
	ISceneNode* _shipNodeZ;					// The ship node that defines defines the BBOX and visual of the ship, also defines the Z rotation*/

public:
	// Charateristics
	f32 velocity;
	u32 healthPoints;

	CSpaceship(const vector3df &position);
	virtual ~CSpaceship();

	virtual void beforeStep(u32 t);
	virtual CEntity *collide(u32 t) { return 0; };
	virtual void collision(CEntity *e);
	virtual void step(u32 t);

	virtual u32 getType() { return CGame::EET_SPACESHIP; };
	virtual u32 getNodeID() { return CGame::ENID_SPACESHIP; };
};

#endif /* CSPACESHIP_H_ */
