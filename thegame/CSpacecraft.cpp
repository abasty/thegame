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

#include "CSpacecraft.h"

using namespace irr;
using namespace irr::core;
using namespace d3;

CSpacecraft::CSpacecraft() : speed(vector3df(0.0, 0.0, -30.0))
{	
	camera = Engine->Smgr->addCameraSceneNodeFPS();
	camera->setTarget(vector3df(0.0, 0.0, -10000000.0));
	camera->setFarValue(5000);

	node = Engine->Smgr->addAnimatedMeshSceneNode(Engine->Smgr->getMesh("media/fighter/fighter1.3ds"), camera);
	node->setPosition(vector3df(0.0, -25.0, 80.0));
	node->setRotation(vector3df(0.0, 90.0, 0.0));
	node->setScale(vector3df(2, 2, 2));
	
 	node->setMaterialFlag(video::EMF_LIGHTING, false);
//	node->getMaterial(0).EmissiveColor = video::SColor(255, 0, 255, 0);

	light = Engine->Smgr->addLightSceneNode(node);
	light->setLightType(video::ELT_SPOT);
//	light->getLightData().Attenuation = vector3df(0, 0.1, 0); 
	light->setRotation(vector3df(0.0, -90.0, 0.0));
}

CSpacecraft::~CSpacecraft()
{
}

void CSpacecraft::step(u32 t)
{
	camera->setPosition(camera->getPosition() + speed * Engine->dt_s);
	Engine->Sound->setListenerPosition(camera->getAbsolutePosition(), camera->getTarget(), vector3df(0,0,0), camera->getUpVector());
}

void CSpacecraft::collision(CEntity* e)
{
	
}

