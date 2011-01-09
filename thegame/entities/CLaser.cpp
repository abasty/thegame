//
// C++ Implementation: CLaser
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

#include "CBarrelLevel.h"
#include "CLaser.h"
#include "COrientedBillboardSceneNode.h"

using namespace d3;

CLaser::CLaser(const vector3df& aPosition, const vector3df& aRotation, const dimension2df& aSize, f32 aSpeed)
{
	static int i = 0;

	node = new COrientedBillboardSceneNode(Engine->Smgr->getRootSceneNode(), Engine->Smgr, 0, aPosition, aSize);
	node->setRotation(aRotation);
 	node->setMaterialType(video::EMT_TRANSPARENT_ALPHA_CHANNEL);
//	node->getMaterial(0).setTexture(0, Engine->Driver->getTexture(i++ & 1 ? "media/laser/laser-green-round.png" : "media/laser/laser-red-round.png"));
	node->getMaterial(0).setTexture(0, Engine->Driver->getTexture(i++ & 1 ? "media/laser/boule-green.png" : "media/laser/laser-red-round.png"));

	matrix4 m;
	m.setRotationDegrees(aRotation);			// get the rotation matrix of the node
	vector3df target(0, 0, 1);			// look forward node relative
	m.transformVect(target);						// look forward after applying the node rotation matrix
	SpeedVector = target.normalize() * aSpeed / 1000.0;
	HalfSizeVector = target.normalize() * aSize.Height / 2.0;
	LastPoint = StartPoint = aPosition;

	StartTime = Engine->Timer->getTime();
	DeathTime = StartTime + 2000;
}

CLaser::~CLaser()
{
	node->remove();
 	node->drop(); // drop it because we have not created it with a add() method. new is like create() methods.
}


void CLaser::collide(u32 t)
{
	// collision space : all entities

	// compute laser segment between last position and new one
	line3d<f32> ray(LastPoint - HalfSizeVector, node->getPosition() + HalfSizeVector);
	s32 ID = Game->getIdFromType(CGame::EET_METEOR);	// TODO for now only meteor but should be "laserable"
	ISceneNode* collided = Engine->Collisions->getSceneNodeFromRayBB(ray, ID);
	if (collided && collided->getID() == ID)
	{
		// laser stops on collision
		removeFlag = true;
		CMeteor* meteor = (CMeteor*) collided->getUserData();
		meteor->collision(this);
	}

	LastPoint = node->getPosition();
}

void CLaser::step(u32 t)
{
	// do collision detection
	collide(t);

	if (t >= DeathTime)
		removeFlag = true;
	else
	{
		node->setPosition(StartPoint + (t - StartTime) * SpeedVector);
	}
}

