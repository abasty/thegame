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

CSpacecraft::CSpacecraft() : _accel(0), velocity(120), healthPoints(100), cameraForShip(true), cameraInCockpit(true)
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
	_shipNodeXY->setVisible(cameraForShip && !cameraInCockpit);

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

	// add a body to manage physics and a geometry to detect collision (but do not interact w/ physics)
	addBodyAndGeom(1, ECF_INACTIVE, _shipNodeZ);
	dBodySetLinearVel(bodyID, 0, 0, velocity);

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
	_weapon = false;
	_weaponLastTime = 0;

	_rotateSpeedInDegreesByFrame = 120.0f * Engine->dt_s;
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
	// TODO: as the node is the center of the rotation, we can simplify this expression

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
		_weapon = false;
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
				cameraForShip = !event.KeyInput.PressedDown;
				if (cameraForShip)
					_cursorControl->setPosition(0.5f, 0.5f);
				return true;
			}
			else if (event.KeyInput.Key == KEY_LCONTROL)
			{
				_weapon = event.KeyInput.PressedDown;
				return true;
			}
			else if (event.KeyInput.Key == KEY_UP)
			{
				event.KeyInput.PressedDown ? _accel = 1.0f : _accel = 0.0f;
				return true;
			}
			else if (event.KeyInput.Key == KEY_DOWN)
			{
				event.KeyInput.PressedDown ? _accel = -1.0f : _accel = 0.0f;
				return true;
			}
			else if (event.KeyInput.Key == KEY_KEY_C && event.KeyInput.PressedDown && cameraForShip)
			{
				cameraInCockpit = !cameraInCockpit;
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
				_weapon = event.MouseInput.Event == EMIE_LMOUSE_PRESSED_DOWN;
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

void CSpacecraft::updateShipNodes()
{
	node->updateAbsolutePosition();
	_aimNode->updateAbsolutePosition();
	_shipNodeXY->updateAbsolutePosition();
	_shipNodeZ->updateAbsolutePosition();
}

void CSpacecraft::updateCameraAndCockpitNodes()
{
	// update camera position and rotation given the controlled node (aim or ship)
	vector3df r = (cameraForShip ? _shipNodeZ : _aimNode)->getAbsoluteTransformation().getRotationDegrees();
	vector3df p = node->getPosition();

	matrix4 m;
	m.setRotationDegrees(r);
	vector3df target = vector3df(0, 0, 1);
	m.transformVect(target);
	target = target.normalize();
	vector3df up = vector3df(0, 1, 0);
	m.transformVect(up);
	up = up.normalize();

	if (cameraForShip && !cameraInCockpit)
		_cameraNode->setPosition(p - target * 50 + up * 20);
	else
		_cameraNode->setPosition(p);
	_cameraNode->setUpVector(up);
	_cameraNode->setTarget(p + target * 2);
	_cameraNode->updateAbsolutePosition();

	// update cockpit node and aim node if needed
	_cockpitNode->setVisible(cameraForShip && cameraInCockpit);
	_shipNodeXY->setVisible(cameraForShip && !cameraInCockpit);

	if (cameraForShip)
	{
		if (cameraInCockpit)
		{
			_cockpitNode->setPosition(p + target * 2);
			_cockpitNode->setRotation(r);
		}
		_aimNode->setRotation(r);
	}

	// update sound listener position TODO: Add the velocity
	Engine->Sound->setListenerPosition(_cameraNode->getAbsolutePosition(), _cameraNode->getTarget(), vector3df(0,0,0), _cameraNode->getUpVector());
}

void CSpacecraft::rotateShipNode(u32 t)
{
	vector2df xyShipControl;

	// get xyControl from mouse
	if (cameraForShip)
		xyShipControl = vector2df((CursorPos.Y - 0.5f) * 2, (CursorPos.X - 0.5f) * 2);
	else
		xyShipControl = vector2df(0.0f, 0.0f);

	//xyControl = vector2df(cos((f32) t * 0.1 * DEGTORAD), cos((f32) t * 0.1 * DEGTORAD));

	// rotation to apply to the controlled node
	vector3df relativeRotation(xyShipControl.X * _rotateSpeedInDegreesByFrame, xyShipControl.Y * _rotateSpeedInDegreesByFrame, 0);

	// apply perturbation if needed
	// TODO: apply perturbation on position (like air hole)
	if (t >= _perturbationTTL)
		_perturbationTTL = 0;

	if (_perturbationTTL != 0)
	{
		relativeRotation.Y += _random.randomf() * (f32) (_perturbationTTL - t) / 500 - 0.5;
		relativeRotation.X += _random.randomf() * (f32) (_perturbationTTL - t) / 500 - 0.5;
	}

	// Finally apply the XY rotation that defines the direction of the ship / aim
	rotateAround2(_shipNodeXY, _shipNodeXY->getPosition(), relativeRotation);

	// The next line just adjust Z rotation of the ship
/*	if (cameraForShip)
		_shipNodeZ->setRotation(vector3df(0.0, 0.0, -relativeRotation.Y * 16.0)); */
}

void CSpacecraft::rotateAimNode(u32 t)
{
	vector2df xyAimControl;

	if (!cameraForShip)
		xyAimControl = vector2df((CursorPos.Y - 0.5f) * 2, (CursorPos.X - 0.5f) * 2);
	else
		xyAimControl = vector2df(0, 0);

	// rotation to apply to the controlled node
	vector3df relativeRotation(xyAimControl.X * _rotateSpeedInDegreesByFrame, xyAimControl.Y * _rotateSpeedInDegreesByFrame, 0);

	// Finally apply the XY rotation that defines the direction of the ship / aim
	rotateAround2(_aimNode, _aimNode->getPosition(), relativeRotation);
}

void CSpacecraft::setTargets(u32 t)
{
	matrix4 m;
	vector3df target;

	// get ship/aim target vector
	m.setRotationDegrees((cameraForShip ? _shipNodeXY : _aimNode)->getRotation());
	target = vector3df(0, 0, 1);
	m.transformVect(target);
	target = target.normalize();

	// find target entity
	vector3df start(node->getAbsolutePosition());
	vector3df end(start + target * 2000.0);
	line3d<f32> ray(start, end);
	CEntity* e =Engine->getEntityFromRay(ray, CGame::ENID_TARGETABLE);
	if (e)
		_targetEntity.setLink(e);

	// update target node
	e = (CEntity*) _targetEntity.getLink();
	_targetNode->setVisible(e);
	if (e)
		_targetNode->setPosition(e->node->getAbsolutePosition());

	// update locked node
	e = (CEntity*) _lockedEntity.getLink();
	_lockedNode->setVisible(e);
	if (e)
		_lockedNode->setPosition(e->node->getAbsolutePosition());
}

void CSpacecraft::useWeapon()
{
	// update ship position
	updateShipNodes();

	// absolute pos / rot of the ship
	matrix4 m =  _aimNode->getAbsoluteTransformation();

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

void CSpacecraft::applyForcesAndVelocity(u32 t)
{
	// compute new speed vector given XY rotation of the ship
	matrix4 m;
	m.setRotationDegrees(_shipNodeXY->getAbsoluteTransformation().getRotationDegrees());
	vector3df target = vector3df(0, 0, 1);
	m.transformVect(target);
	target = target.normalize();

	// update body speed vector given the _shipNodeXY direction and min/max speeds
	const dReal* vODE = dBodyGetLinearVel(bodyID);
	vector3df v(vODE[0], vODE[1], vODE[2]);
	velocity = v.getLength();
	if (velocity < 0)
		velocity = 0;
	if (velocity > 300)
		velocity = 300;
	dBodySetLinearVel(bodyID, target.X * velocity, target.Y * velocity, target.Z * velocity);


	// apply force
	target = target * 100 * _accel;
	dBodyAddForce(bodyID, target.X, target.Y, target.Z);
}

void CSpacecraft::beforeStep(u32 t)
{
	rotateShipNode(t);
	rotateAimNode(t);
	setTargets(t);
	updateShipNodes();
	applyForcesAndVelocity(t);
}

void CSpacecraft::step(u32 t)
{
	// update ship position and associated ODE geometry
	updateShipNodes();
	updateGeomFromNode();
	updateCameraAndCockpitNodes();
	if (_weapon && t - _weaponLastTime > 120)
	{
		_weaponLastTime = t;
		useWeapon();
	}
}

void CSpacecraft::collision(CEntity* e)
{
	if (e->getType() == CGame::EET_METEOR)
	{
		u32 t = Engine->Timer->getTime();

		_perturbationTTL = t + 2000;

		if (healthPoints >= 10)
			healthPoints -= 10;
		else
			healthPoints = 0;
	}
}

