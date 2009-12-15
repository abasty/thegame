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
	node = Engine->Smgr->addDummyTransformationSceneNode();
//	node->setRotation(vector3df(0, 180, 0));

	camera = Engine->Smgr->addCameraSceneNode(0);
//	camera->setTarget(vector3df(0.0, 0.0, -10000000.0));
	camera->setFarValue(5000);

//	node = 0;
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
	
	//camera->bindTargetAndRotation(true);
	updateCamera(); 
}

CSpacecraft::~CSpacecraft()
{
}

void CSpacecraft::updateCamera()
{
	matrix4 m;
	m.setRotationDegrees(node->getRotation());
	     
	vector3df v = vector3df(0, 0, -100); //target
	vector3df u = vector3df(0, 1, 0); //up vector
	m.transformVect(v);
//	v += node->getPosition();
	m.transformVect(u);
	
	camera->setUpVector(u);
	camera->setTarget(v);
}

bool CSpacecraft::event(const SEvent& event)
{
	switch (event.EventType)
	{
		case EET_KEY_INPUT_EVENT:
		{
			if (event.KeyInput.Key == 'A')
			{
				node->setRotation(node->getRotation() + vector3df(0, 0, 10));
				updateCamera();
				return true;
			}
			else if (event.KeyInput.Key == 'Z')
			{
				node->setRotation(node->getRotation() + vector3df(0, 10, 0));
				updateCamera();
				return true;
			}
			return false;
		}

		default:
			return false;
			break;
	}
	
	return false;
}

void CSpacecraft::step(u32 t)
{
//	updateCamera();
	vector3df p = node->getPosition();
	vector3df d = camera->getTarget();
	vector3df v = (d - p).normalize();
	fprintf(stderr, "p = %d %d %d\n", p.X, p.Y, p.Z);
	fprintf(stderr, "d = %d %d %d\n", d.X, d.Y, d.Z);
	fprintf(stderr, "v = %d %d %d\n", v.X, v.Y, v.Z);
	node->setPosition(p + (d - p).normalize() * speed * Engine->dt_s);
	camera->setPosition(node->getPosition());
	Engine->Sound->setListenerPosition(camera->getAbsolutePosition(), d, vector3df(0,0,0), camera->getUpVector());
}

void CSpacecraft::collision(CEntity* e)
{

}

