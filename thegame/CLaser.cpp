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

CLaser::CLaser(const vector3df& aPosition, const vector3df& aRotation, f32 aSpeed)
{
	static int i = 0;

	node = new COrientedBillboardSceneNode(Game->Smgr->getRootSceneNode(), Game->Smgr, 0, aPosition, dimension2df(1, 15));
	node->setRotation(aRotation);
 	node->setMaterialType(video::EMT_TRANSPARENT_ALPHA_CHANNEL);
	node->getMaterial(0).setTexture(0, Engine->Driver->getTexture(i++ & 1 ? "media/laser/laser-green-round.png" : "media/laser/laser-red-round.png"));

	matrix4 m;
	m.setRotationDegrees(aRotation);			// get the rotation matrix of the node
	vector3df target(0, 0, 1);			// look forward node relative
	m.transformVect(target);						// look forward after applying the node rotation matrix
	SpeedVector = target.normalize() * aSpeed / 1000.0;
	StartPoint = aPosition;

	StartTime = Engine->Timer->getTime();
	DeathTime = StartTime + 2000;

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
	if (t >= DeathTime)
		removeFlag = true;
	else
	{
		node->setPosition(StartPoint + (t - StartTime) * SpeedVector);
	}
}

