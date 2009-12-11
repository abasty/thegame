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

CSpacecraft::CSpacecraft() : speed(60)
{	
	camera = Engine->Smgr->addCameraSceneNodeFPS();
	camera->setTarget(vector3df(0.0, 0.0, -10000000.0));
	camera->setFarValue(5000);

	node = 0;
/*	node = Engine->Smgr->addAnimatedMeshSceneNode(Engine->Smgr->getMesh("media/fighter/fighter1.3ds"), camera);
	node->setPosition(vector3df(0.0, -25.0, 80.0));
	node->setRotation(vector3df(0.0, 90.0, 0.0));
	node->setScale(vector3df(2, 2, 2));
	
 	node->setMaterialFlag(video::EMF_LIGHTING, false);
//	node->getMaterial(0).EmissiveColor = video::SColor(255, 0, 255, 0);*/

	light = Engine->Smgr->addLightSceneNode(camera, vector3df(0.0, 0.0, -30.0));
	light->setLightType(video::ELT_SPOT);
	video::SLight& ligthData = light->getLightData(); 
	ligthData.AmbientColor = video::SColor(0, 0, 0, 0);
	ligthData.DiffuseColor = video::SColor(255, 255, 255, 255);
	ligthData.SpecularColor = video::SColor(255, 255, 255, 255);
	ligthData.SpecularColor = video::SColor(0, 0, 0, 0);
	ligthData.InnerCone = 0;
	ligthData.OuterCone = 10;
	ligthData.Attenuation = vector3df(0, 0, 0.00001); 
}

CSpacecraft::~CSpacecraft()
{
}

void CSpacecraft::step(u32 t)
{
	vector3df p = camera->getPosition();
	vector3df d = camera->getTarget();
	camera->setPosition(p + (d - p).normalize() * speed * Engine->dt_s);
	Engine->Sound->setListenerPosition(camera->getAbsolutePosition(), d, vector3df(0,0,0), camera->getUpVector());
}

void CSpacecraft::collision(CEntity* e)
{
	
}

