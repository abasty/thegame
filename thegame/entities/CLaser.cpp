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
	_speedVector = target.normalize() * aSpeed / 1000.0;
	_halfSizeVector = target.normalize() * aSize.Height / 2.0;
	_lastPoint = _startPoint = aPosition;

	_startTime = Engine->Timer->getTime();
	_deathTime = _startTime + 2000;
}

CLaser::~CLaser()
{
	node->remove();
 	node->drop(); // drop it because we have not created it with a add() method. new is like create() methods.
}

CEntity* CLaser::collide(u32 t)
{
	CEntity* e = 0;
	// collision space : all entities

	// compute laser segment between last position and new one
	line3d<f32> ray(_lastPoint - _halfSizeVector, node->getPosition() + _halfSizeVector);
	s32 ID = CGame::ENID_LASERABLE;
	ISceneNode* collidedNode = Engine->Collisions->getSceneNodeFromRayBB(ray, ID);
	if (collidedNode && collidedNode->getID() != -1 && (collidedNode->getID() & ID) != 0)
	{
		// laser stops on collision
		markForRemoval();
		e = (CEntity*) collidedNode->getUserData();
	}
	_lastPoint = node->getPosition();
	return e;
}

void CLaser::step(u32 t)
{
	if (t >= _deathTime)
		markForRemoval();
	else
		node->setPosition(_startPoint + (t - _startTime) * _speedVector);
}

