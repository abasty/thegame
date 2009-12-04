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

using namespace d3;

CLaser::CLaser(const vector3df& position)
{
	IMesh* mesh = Engine->Smgr->getMesh("media/crates/barrel01.3ds");
	
	node = Engine->Smgr->addMeshSceneNode(mesh);
	node->setRotation(vector3df(90, 0, 0));
	node->setScale(vector3df(0.025, 0.25, 0.025));
	node->setPosition(position);

	heart = Engine->Smgr->addMeshSceneNode(mesh, node);
//	heart->setRotation(vector3df(90, 0, 0));
	heart->setScale(vector3df(0.3, 0.9, 0.3));
	
/*	node = Engine->Smgr->addCubeSceneNode(1);
	node->setScale(vector3df(1, 1, 10));*/


 	node->setMaterialFlag(video::EMF_LIGHTING, true);
 	node->setMaterialType(video::EMT_TRANSPARENT_ADD_COLOR);
	node->getMaterial(0).setTexture(0, 0);
	node->getMaterial(0).EmissiveColor = video::SColor(255, 255, 0, 0);

// 	node->setMaterialType(video::EMT_TRANSPARENT_ADD_COLOR);
//	node->getMaterial(0).setTexture(0, Engine->Driver->getTexture("media/crates/laser.jpg"));
//	node->getMaterial(0).setTexture(0, 0);
//	node->getMaterial(0).EmissiveColor = video::SColor(255, 0, 255, 0);
//	node->getMaterial(0).EmissiveColor = video::SColor(255, 255, 0, 0);


 	heart->setMaterialFlag(video::EMF_LIGHTING, true);
	heart->getMaterial(0).setTexture(0, 0);
	heart->getMaterial(0).AmbientColor = video::SColor(255, 255, 255, 255);
	heart->getMaterial(0).DiffuseColor = video::SColor(255, 255, 255, 255);
	heart->getMaterial(0).EmissiveColor = video::SColor(255, 255, 200, 200);
		
	addBBoxBody(((CBarrelLevel*) Engine->Level)->meteors->MeteorsSpaceID, 10);
	dBodySetLinearVel(bodyID, 0, 0, -30);
	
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

