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

CSpacecraft::CSpacecraft() : speed(60), cameraInMode(true)
{
	CursorControl = Engine->Device->getCursorControl();
	CursorControl->setPosition(0.5f, 0.5f);
	CursorPos = CenterCursor = CursorControl->getRelativePosition();
	 	
	node = Engine->Smgr->addEmptySceneNode();

//	ship = Engine->Smgr->addAnimatedMeshSceneNode(Engine->Smgr->getMesh("media/fighter/fighter2.3ds"), node);
	ship = Engine->Smgr->addAnimatedMeshSceneNode(Engine->Smgr->getMesh("media/sbird/essai.obj"), node);
//	ship->setPosition(vector3df(0.0, -25.0, 80.0));
	ship->setRotation(vector3df(0.0, -90.0, 0.0));
	ship->setScale(vector3df(4, 4, 4));
	ship->setMaterialFlag(video::EMF_LIGHTING, false);

/*	ship = Engine->Smgr->addCubeSceneNode(5, node);
	ship->getMaterial(0).setTexture(0, Engine->Driver->getTexture("media/shuttle/S01_512.jpg"));
	ship->setMaterialFlag(video::EMF_LIGHTING, false);*/

	light = Engine->Smgr->addLightSceneNode(node, vector3df(0.0, 0.0, -30.0));
	light->setLightType(video::ELT_SPOT);
	video::SLight& ligthData = light->getLightData(); 
	ligthData.AmbientColor = video::SColor(0);
//	ligthData.DiffuseColor = video::SColor(255, 255, 255, 255);
//	ligthData.SpecularColor = video::SColor(255, 255, 255, 255);
	ligthData.DiffuseColor = video::SColor(0xFF8080FF);
	ligthData.SpecularColor = video::SColor(0xFF8080FF);
	ligthData.SpecularColor = video::SColor(0);
	ligthData.InnerCone = 0;
	ligthData.OuterCone = 10;
	ligthData.Attenuation = vector3df(0, 0, 0.00001);
	node->setRotation(vector3df(0, 180, 0));
	
	camera = Engine->Smgr->addCameraSceneNode(0);
	camera->setFarValue(5000);
	
	laser = Engine->Smgr->addCubeSceneNode(1, ship);
//	laser->getMaterial(0).setTexture(0, Engine->Driver->getTexture("laser/laser-red.png"));
	laser->getMaterial(0).setTexture(0, Engine->Driver->getTexture("laser/laser-blue-green.png"));
	laser->getMaterial(0).MaterialTypeParam = 0.001;
	laser->setPosition(vector3df(250.0, -1, 0.0));
	laser->setScale(vector3df(500, 0, 0.5));
 	laser->setMaterialType(video::EMT_TRANSPARENT_ALPHA_CHANNEL);
	laser->setVisible(false);
}

CSpacecraft::~CSpacecraft()
{
}

void rotateAround2(scene::ISceneNode *node, const core::vector3df &origin,
   const core::vector3df &angle)
{
   // current relative position of node against origin
   core::vector3df pos = node->getPosition() - origin;

   // current rotation of node
   core::vector3df rot = node->getRotation();

   // position were node is when unrotated
   f32 distance = pos.getLength();
   core::vector3df newPos(0,0,distance); // this assumes Z axis points "forward"

   // to calculate new rotation, we need to use 2 matrices
   core::matrix4 m, n;
   m.setRotationDegrees(rot); // current rotation
   n.setRotationDegrees(angle); // rotation to add
   m *= n;
   // find out new position
   m.rotateVect(newPos);
   // get it absolute
   newPos += origin;

   // get new rotation of node
   core::vector3df newRot = m.getRotationDegrees();

   // set position
   node->setPosition(newPos);

   // set rotation
   node->setRotation(newRot);

//   cout << "X: " << newRot.X << ", Y: " << newRot.Y << ", Z: " << newRot.Z       <<endl;
}

bool CSpacecraft::event(const SEvent& event)
{
	switch (event.EventType)
	{
		case EET_KEY_INPUT_EVENT:
		{
			if (event.KeyInput.Key == 'A' && event.KeyInput.PressedDown)
			{
				// en prolongation de l'axe X
//				node->setRotation(node->getRotation() + vector3df(0, 0, -5));
				rotateAround2(ship, ship->getPosition(), vector3df(0, 0, 5));
//				ship->setRotation(ship->getRotation() + vector3df(0, 0, 5));
				return true;
			}
			else if (event.KeyInput.Key == 'Z' && event.KeyInput.PressedDown)
			{
//				node->setRotation(node->getRotation() + vector3df(0, 0, 5));
				rotateAround2(ship, ship->getPosition(), vector3df(0, 0, -5));
				return true;
			}
			else if (event.KeyInput.Key == 'C' && event.KeyInput.PressedDown)
			{
				cameraInMode = !cameraInMode;
				return true;
			}
			return false;
		}

		case EET_MOUSE_INPUT_EVENT:
			if (event.MouseInput.Event == EMIE_MOUSE_MOVED)
			{
				CursorPos = CursorControl->getRelativePosition();
				return true;
			}
			break;

		default:
			return false;
			break;
	}
	
	return false;
}

void CSpacecraft::step(u32 t)
{
	if (CursorPos != CenterCursor)
	{
		f32 RotateSpeed = 10;
		vector3df relativeRotation;
		
		relativeRotation.Y -= (0.5f - CursorPos.X) * RotateSpeed;
		relativeRotation.X -= (0.5f - CursorPos.Y) * RotateSpeed;

//		relativeRotation.Z -= relativeRotation.Y;

		// reset cursor position
//		CursorControl->setPosition(0.5f, 0.5f);
//		CenterCursor = CursorControl->getRelativePosition();
//		CursorPos = CenterCursor;
		
		//rotateAround2(node, node->getPosition(), relativeRotation);
		node->setRotation(node->getRotation() + relativeRotation);
	}

	matrix4 m;
	m.setRotationDegrees(node->getRotation());		// get the rotation matrix of the node
	vector3df position = node->getPosition();
	     
	vector3df target = vector3df(0, 0, 1);			// look forward node relative
	m.transformVect(target);						// look forward after applying the node rotation matrix
	target = target.normalize();
	
	m.setRotationDegrees(node->getRotation());		// get the rotation matrix of the node
	vector3df up = vector3df(0, 1, 0);				// same thing for the up vector
	m.transformVect(up);
	up = up.normalize();

	node->setPosition(position + target * speed * Engine->dt_s);
	
	if (!cameraInMode)
	{
		camera->setPosition(node->getPosition() + target * -50 + vector3df(0, 10, 10));
//		camera->setPosition(node->getPosition() + vector3df(0, 20, 50));
//		camera->setUpVector(vector3df(0, 1, 0));
		camera->setUpVector(up);
		camera->setTarget(node->getPosition()); 
	}
	else
	{
		camera->setPosition(node->getPosition());
//		camera->setUpVector(vector3df(0, 1, 0));
		camera->setUpVector(up);
		camera->setTarget(target * 10 + position);
	}

	Engine->Sound->setListenerPosition(camera->getAbsolutePosition(), camera->getTarget(), vector3df(0,0,0), camera->getUpVector());
}

void CSpacecraft::collision(CEntity* e)
{

}

