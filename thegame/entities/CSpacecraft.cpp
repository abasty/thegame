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
#include "CMeteor.h"
#include "CLaser.h"

using namespace irr;
using namespace irr::core;
using namespace d3;

CSpacecraft::CSpacecraft() : Speed(120), Accel(0), HP(100), HPTTL(0), CameraInMode(true)
{
	Engine->registerForEvents(this);
	_cursorControl = Engine->Device->getCursorControl();
	_cursorControl->setPosition(0.5f, 0.5f);
	CursorPos = CenterCursor = _cursorControl->getRelativePosition();
	 	
	// The entity node defines only the position of the spacecraft (empty node)
	node = Engine->Smgr->addEmptySceneNode(0, 0);

	// The aim node
	_aimNode = Engine->Smgr->addEmptySceneNode(node, 0);

	// The ship node that defines XY rotation (empty node), i.e the direction
	_shipNodeXY = Engine->Smgr->addEmptySceneNode(node, 0);
	_shipNodeXY->setVisible(false);

	// The ship node that defines defines the BBOX and visual of the ship, also defines the Z rotation
	IMesh* mesh = Engine->Smgr->getMesh("media/sbird/sbird.obj");
	matrix4 r, s;
	r.setRotationDegrees(vector3df(0, -90.0, 0.0));
	s.setScale(4.0);
	Engine->Smgr->getMeshManipulator()->transform(mesh, r);
	Engine->Smgr->getMeshManipulator()->transform(mesh, s);
	_shipNodeZ = Engine->Smgr->addMeshSceneNode(mesh, _shipNodeXY, getNodeID());
	_shipNodeZ->setMaterialTexture(1, Engine->Driver->getTexture("media/sbird/elian.jpg"));
	_shipNodeZ->setMaterialTexture(0, Engine->Driver->getTexture("media/images/tycho2-polar2.jpeg"));
	_shipNodeZ->setMaterialType(video::EMT_REFLECTION_2_LAYER);

	// go the reverse way
	_shipNodeXY->setRotation(vector3df(0, 180, 0));

	// The light on the ship
	_lightNode = Engine->Smgr->addLightSceneNode(_shipNodeXY, vector3df(0.0, 0.0, -30.0));
	_lightNode->setID(0);
	_lightNode->setLightType(video::ELT_SPOT);
	video::SLight& ligthData = _lightNode->getLightData(); 
	ligthData.AmbientColor = video::SColor(0);
	ligthData.DiffuseColor = video::SColor(0xFF8080FF);
	ligthData.SpecularColor = video::SColor(0xFF8080FF);
	ligthData.SpecularColor = video::SColor(0);
	ligthData.InnerCone = 0;
	ligthData.OuterCone = 10;
	ligthData.Attenuation = vector3df(0, 0, 0.00001);

	// add a geometry to the ship node to detect collision (but do not interact w/ physics)
	addBBoxPhysics(0, ECF_INACTIVE, _shipNodeXY);

	// camera node
	_cameraNode = Engine->Smgr->addCameraSceneNode(0);
	_cameraNode->setFarValue(5000);
	_cameraNode->setID(0);

	// cockpit node
	mesh = Engine->Smgr->getMesh("media/cockpits/cockpit2.obj");
	_cockpitNode = Engine->Smgr->addMeshSceneNode(mesh, 0, 0);

	// Target node
	_targetNode = Engine->Smgr->addBillboardSceneNode(0, core::dimension2d<f32>(50.0f, 50.0f));
	video::ITexture* texture = Engine->Driver->getTexture("media/images/cercle-magenta.png");
	_targetNode->setMaterialTexture(0, texture);
	_targetNode->setMaterialFlag(video::EMF_LIGHTING, false);
	_targetNode->setMaterialType(video::EMT_TRANSPARENT_ALPHA_CHANNEL);
	_targetNode->setVisible(false);

	// Locked node
	_lockedNode = Engine->Smgr->addBillboardSceneNode(0, core::dimension2d<f32>(50.0f, 50.0f));
	texture = Engine->Driver->getTexture("media/images/cercle-red.png");
	_lockedNode->setMaterialTexture(0, texture);
	_lockedNode->setMaterialFlag(video::EMF_LIGHTING, false);
	_lockedNode->setMaterialType(video::EMT_TRANSPARENT_ALPHA_CHANNEL);
	_lockedNode->setVisible(false);

	_perturbationTTL = 0;
	_weapon2 = false;
	_weapon2LastT = 0;
}

CSpacecraft::~CSpacecraft()
{
	Engine->unRegisterForEvents(this);
	_targetNode->remove();
	_lockedNode->remove();
	node->remove();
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

bool CSpacecraft::handleEvent(const SEvent& event)
{
	if (Engine->Timer->isStopped())
	{
		_weapon2 = false;
		return false;
	}

	switch (event.EventType)
	{
		case EET_KEY_INPUT_EVENT:
		{
			if (event.KeyInput.Key == 'A' && event.KeyInput.PressedDown)
			{
				return true;
			}
			else if (event.KeyInput.Key == 'Z' && event.KeyInput.PressedDown)
			{
				return true;
			}
			else if (event.KeyInput.Key == KEY_LSHIFT)
			{
				CameraInMode = !event.KeyInput.PressedDown;
				if (CameraInMode)
					_cursorControl->setPosition(0.5f, 0.5f);
				return true;
			}
			else if (event.KeyInput.Key == KEY_LCONTROL)
			{
				_weapon2 = event.KeyInput.PressedDown;
				return true;
			}
			else if (event.KeyInput.Key == KEY_UP)
			{
				Accel = event.KeyInput.PressedDown ? +50 : 0;
				return true;
			}
			else if (event.KeyInput.Key == KEY_DOWN)
			{
				Accel = event.KeyInput.PressedDown ? -100 : 0;
				return true;
			}
			return false;
		}

		case EET_MOUSE_INPUT_EVENT:
		{
			if (event.MouseInput.Event == EMIE_MOUSE_MOVED)
			{
				CursorPos = _cursorControl->getRelativePosition();
				return true;
			}
			else if (event.MouseInput.Event == EMIE_RMOUSE_PRESSED_DOWN && _targetEntity.getLink() != 0)
			{
				_lockedEntity.setLink(_targetEntity.getLink());
				return true;
			}
			else if (event.MouseInput.Event == EMIE_LMOUSE_PRESSED_DOWN || event.MouseInput.Event == EMIE_LMOUSE_LEFT_UP)
			{
				_weapon2 = event.MouseInput.Event == EMIE_LMOUSE_PRESSED_DOWN;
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
	ISceneNode* controledNode = CameraInMode ? _shipNodeXY : _aimNode;

	// Manage speed
	Speed += Accel * Engine->dt_s;
	if (Speed < 0)
		Speed = 0;
	if (Speed > 300)
		Speed = 300;

	// Manage perturbation time
	if (t >= _perturbationTTL)
		_perturbationTTL = 0;

	// compute target entity
	matrix4 m;
	m.setRotationDegrees(controledNode->getRotation());		// get the rotation matrix of the node
	vector3df target = vector3df(0, 0, 1);			// look forward node relative
	m.transformVect(target);						// look forward after applying the node rotation matrix
	target = target.normalize();

	vector3df start(node->getAbsolutePosition());
	vector3df end(start + target * 2000.0);
	line3d<f32> ray(start, end);
	s32 ID = CGame::ENID_METEOR;
	ISceneNode* collidedNode = Engine->Smgr->getSceneCollisionManager()->getSceneNodeFromRayBB(ray, ID);
	if (collidedNode && collidedNode->getID() == ID)
		_targetEntity.setLink((CEntity*) collidedNode->getUserData());

	// update target node
	CEntity* entity = (CEntity*) _targetEntity.getLink();
	_targetNode->setVisible(entity);
	if (entity)
		_targetNode->setPosition(entity->node->getAbsolutePosition());

	// update locked node
	entity = (CEntity*) _lockedEntity.getLink();
	_lockedNode->setVisible(entity);
	if (entity)
		_lockedNode->setPosition(entity->node->getAbsolutePosition());

	// Compute ship / aim rotation given mouse position
	f32 RotateSpeed = 10;
	vector3df relativeRotation;
	relativeRotation.Y = -(0.5f - CursorPos.X) * RotateSpeed;
	relativeRotation.X = -(0.5f - CursorPos.Y) * RotateSpeed;

	// apply perturbation if needed FIXME : should apply to _shipNodeXY only not _aimNode
	if (_perturbationTTL)
	{
		relativeRotation.Y += _random.randomf() * (f32) (_perturbationTTL - t) / 500 - 0.5;
		relativeRotation.X += _random.randomf() * (f32) (_perturbationTTL - t) / 500 - 0.5;
	}

	// Finally apply the XY rotation that defines the direction of the ship / aim
	// TODO: as the node is the center of the rotation, we can simplify this expression
	rotateAround2(controledNode, controledNode->getPosition(), relativeRotation);

	// The next line just adjust Z rotation of the ship
	if (CameraInMode)
		_shipNodeZ->setRotation(vector3df(0.0, 0.0, -relativeRotation.Y * 16.0));

	// update ship position
	node->updateAbsolutePosition();
	_aimNode->updateAbsolutePosition();
	_shipNodeXY->updateAbsolutePosition();
	_shipNodeZ->updateAbsolutePosition();

	// get a vector to "go ahead (Z)", related to the ship XY rotation
	m.setRotationDegrees(_shipNodeXY->getAbsoluteTransformation().getRotationDegrees());
	target = vector3df(0, 0, 1);
	m.transformVect(target);
	target = target.normalize();

	// node manages the position of the ship, so apply the speed vector to the current position to have the new one
	node->setPosition(node->getPosition() + target * Speed * Engine->dt_s);

	// update ship position
	node->updateAbsolutePosition();
	_aimNode->updateAbsolutePosition();
	_shipNodeXY->updateAbsolutePosition();
	_shipNodeZ->updateAbsolutePosition();

	// update the ODE geometry from the entity
	// TODO: this should take _shipNodeZ position / rotation
	updateGeomFromNode();

	// create laser if needed (i.e. if +attack)
	if (_weapon2 && t - _weapon2LastT > 120)
	{
		_weapon2LastT = t;

		// absolute pos / rot of the ship
		matrix4 m = (CameraInMode ? _shipNodeZ : _aimNode)->getAbsoluteTransformation();

		// relative laser gun positions
		vector3df p1(20, 0, 0);
		vector3df p2(10, 5, 0);
		vector3df p3(-20, 0, 0);
		vector3df p4(-10, 5, 0);

		// default laser direction (i.e. where the ship look at)
		vector3df rotation = m.getRotationDegrees();

		// absolute position of the laser guns
		m.transformVect(p1);
		m.transformVect(p2);
		m.transformVect(p3);
		m.transformVect(p4);

		if (_lockedEntity.getLink())
		{
			CEntity* entity = (CEntity*) _lockedEntity.getLink();
			// laser direction to the targeted
			vector3df t = entity->node->getAbsolutePosition();
			Engine->Level->markForAddEntity(new CLaser(p1, rotation));
			Engine->Level->markForAddEntity(new CLaser(p2, (t - p2).getHorizontalAngle()));
			Engine->Level->markForAddEntity(new CLaser(p3, rotation));
			Engine->Level->markForAddEntity(new CLaser(p4, (t - p4).getHorizontalAngle()));
		}
		else
		{
			Engine->Level->markForAddEntity(new CLaser(p1, rotation));
			Engine->Level->markForAddEntity(new CLaser(p2, rotation));
			Engine->Level->markForAddEntity(new CLaser(p3, rotation));
			Engine->Level->markForAddEntity(new CLaser(p4, rotation));
		}


		irrklang::ISound* snd = Engine->Sound->play2D("media/sound/28910__junggle__btn100.wav", false, false, true);
		if (snd)
		{
			snd->setVolume(0.2);
			snd->drop();
		}
	}

	// update camera position and rotation given the controled node (aim or ship)
	vector3df r = (CameraInMode ? _shipNodeZ : _aimNode)->getAbsoluteTransformation().getRotationDegrees();
	vector3df p = node->getPosition();

	m.setRotationDegrees(r);

	target = vector3df(0, 0, 1);
	m.transformVect(target);
	target = target.normalize();
	vector3df up = vector3df(0, 1, 0);
	m.transformVect(up);
	up = up.normalize();

	_cameraNode->setPosition(p);
	_cameraNode->setUpVector(up);
	_cameraNode->setTarget(p + target * 2);
	_cameraNode->updateAbsolutePosition();

	// update cockpit node and aim node if needed
	if (CameraInMode)
	{
		_aimNode->setRotation(r);
		_cockpitNode->setVisible(true);
		_cockpitNode->setPosition(p + target * 2);
		_cockpitNode->setRotation(r);
	}
	else
	{
		_cockpitNode->setVisible(false);
	}

	// update sound listener position
	Engine->Sound->setListenerPosition(_cameraNode->getAbsolutePosition(), _cameraNode->getTarget(), vector3df(0,0,0), _cameraNode->getUpVector());
}

void CSpacecraft::collision(CEntity* e)
{
	if (e->getType() == CGame::EET_METEOR)
	{
		u32 t = Engine->Timer->getTime();

		_perturbationTTL = t + 2000;

		if (HPTTL < t)
			HPTTL = 0;

		if (HPTTL == 0)
		{
			if (HP >= 10)
				HP -= 10;
			else
				HP = 0;
			HPTTL = t + 350;
		}
	}
}

