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
#include "CRotativeFaceSceneNode.h"

using namespace d3;

CLaser::CLaser(const vector3df& aStartPoint, const vector3df& aDirection)
{
	node = new COrientedBillboardSceneNode(Game->Smgr->getRootSceneNode(), Game->Smgr, 0, aStartPoint, dimension2df(2, 50));
	node->setRotation(aDirection);

	node->getMaterial(0).setTexture(0, Engine->Driver->getTexture("laser/laser-red.png"));
	node->getMaterial(0).MaterialTypeParam = 0.001;
 	node->setMaterialType(video::EMT_TRANSPARENT_ALPHA_CHANNEL);

// 	node->setDebugDataVisible(0xFFFFFFFF);

	addBBoxBody(((CBarrelLevel*) Engine->Level)->meteors->MeteorsSpaceID, 10);
	dBodySetLinearVel(bodyID, 0, 0, -530);
	
	deathTime = Engine->Timer->getTime() + 1000;	// 3 sec live time
}

CLaser::~CLaser()
{
	node->remove();
}

void CLaser::step(u32 t)
{
	if (t >= deathTime)
		removeFlag = true;
}

