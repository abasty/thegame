//
// C++ Implementation: CSpacecraft
//
// Description:
//
//
// Author: Alain Basty <alain.basty@free.fr>, (C) 2009
//
// Copyright: See COPYING file that comes with this distribution
//
//

#include "spacecraft.h"

using namespace irr;
using namespace irr::core;
using namespace d3;

CSpacecraft::CSpacecraft() : dt(10), speed(vector3df(0.0, 0.0, -100.0))
{
//	node->setScale(vector3df(0.2, 0.2, 0.2));
	
	camera = Engine->Smgr->addCameraSceneNodeFPS();
	camera->setTarget(vector3df(0.0, 0.0, -10000000.0));

	node = Engine->Smgr->addAnimatedMeshSceneNode(Engine->Smgr->getMesh("media/fighter/fighter1.3ds"), camera);
	node->setPosition(vector3df(0.0, -25.0, 80.0));
	node->setRotation(vector3df(0.0, 90.0, 0.0));
	node->setScale(vector3df(2, 2, 2));
	
 	node->setMaterialFlag(video::EMF_LIGHTING, false);
/*	texturePath = stringc("media/crates/") + stringc(images[factory->R.random() % 8]) + stringc(".jpg");
	texture = Engine->Driver->getTexture(texturePath.c_str());
	node->getMaterial(0).setTexture(0, texture);*/
	node->getMaterial(0).EmissiveColor = video::SColor(255, 0, 255, 0);
}

CSpacecraft::~CSpacecraft()
{
}

void CSpacecraft::step(u32 t)
{
	if (t - last_t > dt)
	{
		last_t = t;
		camera->setPosition(camera->getPosition() + speed * dt / 1000.0);
		Engine->Sound->setListenerPosition(camera->getAbsolutePosition(), camera->getTarget(), vector3df(0,0,0), camera->getUpVector());
	}
}

