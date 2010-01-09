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
	static int i = 0;

	node = new COrientedBillboardSceneNode(Game->Smgr->getRootSceneNode(), Game->Smgr, 0, aStartPoint, dimension2df(1, 15));
	node->setRotation(aDirection);

//	node->getMaterial(0).setTexture(0, Engine->Driver->getTexture("laser/laser-blue-green.png"));
	node->getMaterial(0).setTexture(0, Engine->Driver->getTexture(i & 1 ? "media/laser/laser-green-round.png" : "media/laser/laser-red-round.png"));
	i++;
//	node->getMaterial(0).MaterialTypeParam = 0.001;
 	node->setMaterialType(video::EMT_TRANSPARENT_ALPHA_CHANNEL);

// 	node->setDebugDataVisible(0xFFFFFFFF);


 	// TODO Laser will not have a mass
//	addBBoxBody(((CBarrelLevel*) Engine->Level)->meteors->MeteorsSpaceID, 10);
	addBBoxBody(0, 10);
	
	matrix4 m;
	m.setRotationDegrees(aDirection);			// get the rotation matrix of the node
	vector3df target(0, 0, 1);			// look forward node relative
	m.transformVect(target);						// look forward after applying the node rotation matrix
	target = target.normalize() * 500;

	dBodySetLinearVel(bodyID, target.X, target.Y, target.Z);

	deathTime = Engine->Timer->getTime() + 2000;	// 3 sec live time

	irrklang::ISound* snd = Engine->Sound->play2D("media/sound/28910__junggle__btn100.wav", false, false, true);
	snd->drop();
}

CLaser::~CLaser()
{
	node->remove();
 	node->drop();
}

void CLaser::step(u32 t)
{
	if (t >= deathTime)
		removeFlag = true;
}

