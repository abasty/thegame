//
// C++ Implementation: CBarrelLevel
//
// Description:
//
//
// Author: Alain Basty <alain.basty@free.fr>, (C) 2009
//
// Copyright: See COPYING file that comes with this distribution
//
//

#include <irrlicht.h>
#include "CEngine.h"
#include "CGame.h"
#include "CBarrelLevel.h"

#include "COrientedBillboardSceneNode.h"

using namespace irr;
using namespace irr::core;
using namespace irr::scene;

using namespace d3;

CBarrelLevel::CBarrelLevel() : CLevel()
{
	Engine->registerForEvents(this);

	Engine->Device->getCursorControl()->setVisible(false);
	
	// TODO First texture sometimes fails to load correctly
	aim = Engine->Driver->getTexture("media/particles/aim.bmp");
	menu = Engine->Driver->getTexture("media/menu/pause.png");
	Engine->Driver->makeColorKeyTexture(aim, core::position2d<s32>(0,0));

	PhysicsWorldID = dWorldCreate();
	PhysicsSpaceID = dSimpleSpaceCreate(0);
	PhysicsContactGroupID = dJointGroupCreate(0);

//	SkyBox = Engine->Smgr->addSkyDomeSceneNode(Engine->Driver->getTexture("media/images/tycho2.jpeg"), 16, 16, 1);
//	SkyBox = Engine->Smgr->addSkyDomeSceneNode(Engine->Driver->getTexture("media/images/yale8.jpeg"), 16, 16, 1);
	SkyBox = Engine->Smgr->addSkyDomeSceneNode(Engine->Driver->getTexture("media/images/hipp2.jpeg"), 128, 64, 1);

#if 0
	SkyBox = Engine->Smgr->addSkyBoxSceneNode(
		Engine->Driver->getTexture("media/skybox/sky.jpg"),
		Engine->Driver->getTexture("media/skybox/sky.jpg"),
		Engine->Driver->getTexture("media/skybox/sky.jpg"),
		Engine->Driver->getTexture("media/skybox/sky_front.jpg"),
		Engine->Driver->getTexture("media/skybox/sky.jpg"),
		Engine->Driver->getTexture("media/skybox/sky.jpg"),
		0, 0
	);
#endif
	
	Engine->Smgr->setAmbientLight(video::SColorf(1, 1, 1));
	ILightSceneNode* lightNode = Engine->Smgr->addLightSceneNode(0, vector3df(0, 0, 0), video::SColorf(1, 1, 1), 10000, 0);
	lightNode->setLightType(video::ELT_DIRECTIONAL);
	lightNode->setRotation(vector3df(0, 120, 0));
	
//	lightNode->getLightData().Attenuation = vector3df(1.0f, 1.0f / 10000, 1.0f / (10000 * 10000)); 
		
	meteors = new CMeteorFactory();
	addEntity(spacecraft = new CSpacecraft());
	addEntity(shuttle = new CShuttle());
	
	meteors->last_t = -12000;
	
	irrklang::ISound* snd = Engine->Sound->play2D("media/sound/electroscape1.ogg", true, false, true);
	if (snd)
	{
		snd->setVolume(0.1);
		snd->drop();
	}
	
	ScoreFont = Engine->Env->getFont("media/fonts/lcd28.xml");

	weapon2_last_t = 0;
	weapon2 = false;
}

CBarrelLevel::~CBarrelLevel()
{
	dJointGroupDestroy(PhysicsContactGroupID);
	Engine->unRegisterForEvents(this);
	delete meteors;

	// If the game has been paused in this level
	if (Engine->Timer->isStopped())
		Engine->Timer->start();
}

bool CBarrelLevel::handleEvent(const SEvent& event)
{
	// Pause key
	if (event.EventType == EET_KEY_INPUT_EVENT && event.KeyInput.Key == 'P' && event.KeyInput.PressedDown)
	{
		if (Engine->Timer->isStopped())
			Engine->Timer->start();
		else
		{
			Engine->Timer->stop();
			weapon2 = false;
		}
		return true;
	}

	// Mouse Buttons
	if (!Engine->Timer->isStopped())
	{
		if ((event.EventType == EET_MOUSE_INPUT_EVENT && event.MouseInput.Event == EMIE_RMOUSE_PRESSED_DOWN && meteors->hilighted))
		{
			meteors->selected = meteors->hilighted;
	//			dBodySetAngularVel(meteors->selected->bodyID, 20, 0, 0);
			vector3df v = (spacecraft->node->getPosition() - meteors->selected->node->getPosition()).normalize() * 3E5;
			dBodyAddForce(meteors->selected->bodyID, v.X, v.Y, v.Z);
			meteors->launched = 0;
			return true;
		}
		else if ((event.EventType == EET_MOUSE_INPUT_EVENT && event.MouseInput.Event == EMIE_RMOUSE_LEFT_UP && meteors->selected))
		{
			matrix4 m;
			m.setRotationDegrees(spacecraft->node->getRotation());		// get the rotation matrix of the node
			vector3df toZ = vector3df(0, 0, 1);			// look forward node relative
			m.transformVect(toZ);						// look forward after applying the node rotation matrix
			toZ = toZ.normalize() * 500;
			dBodySetLinearVel(meteors->selected->bodyID, toZ.X, toZ.Y, toZ.Z);
			meteors->selected->node->setVisible(true);
			meteors->launched = meteors->selected;
			meteors->selected = 0;
			return true;
		}
		else if ((event.EventType == EET_MOUSE_INPUT_EVENT && (event.MouseInput.Event == EMIE_LMOUSE_PRESSED_DOWN || event.MouseInput.Event == EMIE_LMOUSE_LEFT_UP)))
		{
			weapon2 = event.MouseInput.Event == EMIE_LMOUSE_PRESSED_DOWN;
			return true;
		}
	}

	return false;
}

void CBarrelLevel::nearCallback(void *data, dGeomID o1, dGeomID o2)
{
	dBodyID b1 = dGeomGetBody(o1);
	dBodyID b2 = dGeomGetBody(o2);
	dContact contacts[MaxContacts];
	// colliding two non-space geoms, so generate contact
	// points between o1 and o2
	for(int i = 0; i < MaxContacts; i++)
	{		
		contacts[i].surface.mode = dContactBounce;
		contacts[i].surface.mu = dInfinity;
		contacts[i].surface.bounce = 0.1;
		contacts[i].surface.bounce_vel = 0.1;
	}
	int num_contacts = dCollide(o1, o2, MaxContacts, &contacts[0].geom, sizeof(contacts[0]));
	// add these contacts points to the simulation
	for(int i = 0; i < num_contacts; i++)
	{
		dJointID c = dJointCreateContact(PhysicsWorldID, PhysicsContactGroupID, &contacts[i]);
		dJointAttach(c, b1, b2);
	}

	// TODO: Maybe call collision() for each contact point ? Pass the contacts array to the collision method. 
	if (num_contacts)
	{
		CEntity* m1 = (CEntity*) dGeomGetData(o1);
		CEntity* m2 = (CEntity*) dGeomGetData(o2);
		if (m1)
			m1->collision(m2);
		if (m2)
			m2->collision(m1);
	}
}

void CBarrelLevel::step(u32 t)
{
	// create new crates when needed near the shuttle // TODO call step() on meteor factory ? Implement Stepable interface
	if (t - meteors->last_t > 200)
	{
		meteors->last_t = t;
		meteors->addMeteor(vector3df(R.random(300) - 150, R.random(300) - 150, shuttle->node->getPosition().Z + shuttle->node->getTransformedBoundingBox().getExtent().Z / 2 + 10));
	}
	
	// create laser if needed TODO move to spacecraft
	if (weapon2 && t - weapon2_last_t > 120)
	{
		weapon2_last_t = t;
		matrix4 m = spacecraft->Ship->getAbsoluteTransformation();
		vector3df p1(20, 0, 0);
		vector3df p2(10, 5, 0);
		vector3df p3(-20, 0, 0);
		vector3df p4(-10, 5, 0);
		m.transformVect(p1);
		m.transformVect(p2);
		m.transformVect(p3);
		m.transformVect(p4);

		addEntity(new CLaser(p1, spacecraft->node->getRotation()));
		addEntity(new CLaser(p2, spacecraft->node->getRotation()));
		addEntity(new CLaser(p3, spacecraft->node->getRotation()));
		addEntity(new CLaser(p4, spacecraft->node->getRotation()));

		irrklang::ISound* snd = Engine->Sound->play2D("media/sound/28910__junggle__btn100.wav", false, false, true);
		if (snd)
		{
			snd->setVolume(0.2);
			snd->drop();
		}
	}

	stepEntities(t);
	purgeEntities();

	// stop meteors->selected if near spacecraft TODO: move to CMeteor step
	if (meteors->selected)
	{
		vector3df spacecraftPosition = spacecraft->node->getPosition();
		if (meteors->selected->node->getPosition().getDistanceFrom(spacecraftPosition) < 50)
		{
			dBodySetLinearVel(meteors->selected->bodyID, 0, 0, 0);
			dBodySetPosition(meteors->selected->bodyID, spacecraftPosition.X, spacecraftPosition.Y, spacecraftPosition.Z);
			meteors->selected->node->setVisible(false);
		}
	}
	 
	//  
	// TODO: move standard collision code to engine

	// collide all crates together and apply collision forces to them
	dSpaceCollide(meteors->MeteorsSpaceID, 0, &staticNearCallback);
	// collide all crates and shuttle
	dSpaceCollide2((dGeomID) meteors->MeteorsSpaceID, shuttle->geomID, 0, &staticNearCallback);
	// collide all crates and space craft
	dSpaceCollide2((dGeomID) meteors->MeteorsSpaceID, spacecraft->geomID, 0, &staticNearCallback);
	// simulation step TODO: move to engine
	dWorldQuickStep(PhysicsWorldID, Engine->dt_s * Engine->Timer->getSpeed());
	dJointGroupEmpty(PhysicsContactGroupID);

	updateEntitiesFromBodies();

	// compute hilighted crate
	if (!meteors->selected)
	{
		matrix4 m;
		m.setRotationDegrees(spacecraft->node->getRotation());		// get the rotation matrix of the node

		vector3df target = vector3df(0, 0, 1);			// look forward node relative
		m.transformVect(target);						// look forward after applying the node rotation matrix
		target = target.normalize();

		vector3df start(spacecraft->node->getAbsolutePosition());
		vector3df end(start + target * 2000.0);
		line3d<f32> ray(start, end);
		s32 ID = Game->getIdFromType(CGame::EET_METEOR);
		ISceneNode* node = Engine->Smgr->getSceneCollisionManager()->getSceneNodeFromRayBB(ray, ID);
		meteors->hilighted = node && node->getID() == ID ? (CMeteor*) node->getUserData() : meteors->hilighted;
	}
}	

void CBarrelLevel::draw()
{
	core::dimension2d<u32> screenSize = Engine->Driver->getScreenSize();

	CLevel::draw();

	if (Engine->Timer->isStopped())
	{
		// Sometimes displays a white texture. Does not rely on sizes nor use of alpha, nor color
		// Like the texture itself is corrupted. Memory problem on the device ?
		Engine->Driver->draw2DImage(
			menu,
			rect<s32>(0, 0, screenSize.Width, screenSize.Height),
			rect<s32>(0, 0, menu->getOriginalSize().Width, menu->getOriginalSize().Height),
			0, 0, true
		);

/*		stringc tmp = stringc(menu->getOriginalSize().Width) + "x" + stringc(menu->getOriginalSize().Height);
		Engine->Device->getLogger()->log(tmp.c_str(), ELL_WARNING);*/
	}

	Engine->Driver->draw2DImage(aim, position2d<s32>(screenSize.Width / 2 - 16,screenSize.Height / 2 - 16), rect<s32>(0, 0, 31, 31), 0, video::SColor(100,255,255,255), true);

	wchar_t scoreStr[64];
	swprintf(scoreStr, 64, L"SCORE: %07u", Game->Score);
	core::dimension2d<u32> scoreSize = ScoreFont->getDimension(scoreStr);
//	ScoreFont->draw(scoreStr, core::rect<s32>(0, screenSize.Height - scoreSize.Height, 0, 0), video::SColor(200,255,255,255));
	ScoreFont->draw(scoreStr, core::rect<s32>(screenSize.Width - scoreSize.Width, 0, 0, 0), video::SColor(200,255,255,255));

	swprintf(scoreStr, 64, L"RECORD: %07u", Game->Record);
	scoreSize = ScoreFont->getDimension(scoreStr);
	ScoreFont->draw(scoreStr, core::rect<s32>(screenSize.Width - scoreSize.Width, scoreSize.Height, 0, 0), video::SColor(200,255,255,255));

	swprintf(scoreStr, 64, L"SPEED: %04u", (u32) spacecraft->Speed);
	ScoreFont->draw(scoreStr, core::rect<s32>(0, 0, 0, 0), video::SColor(200,255,255,255));

	swprintf(scoreStr, 64, L"HP: %04u", (u32) spacecraft->HP);
	ScoreFont->draw(scoreStr, core::rect<s32>(0, scoreSize.Height, 0, 0), video::SColor(200,255,255,255));

/*
	matrix4 m;
	m.setRotationDegrees(spacecraft->node->getRotation());		// get the rotation matrix of the node
	vector3df position = spacecraft->node->getPosition();
	     
	vector3df toZ = vector3df(0, 0, 1);			// look forward node relative
	vector3df toY = vector3df(0, 1, 0);			// look forward node relative
	vector3df toX = vector3df(1, 0, 0);			// look forward node relative
	m.transformVect(toZ);						// look forward after applying the node rotation matrix
	toZ = toZ.normalize();
	m.transformVect(toY);
	toY = toY.normalize();
	m.transformVect(toX);
	toX = toX.normalize(); 
	
	video::SMaterial mat;
	mat.Lighting=false;
	Engine->Driver->setMaterial(mat);
	Engine->Driver->setTransform(video::ETS_WORLD, core::matrix4());
	
	Engine->Driver->draw3DLine(position,position + toZ * 100, video::SColor(255, 0, 0, 255)); 	
	Engine->Driver->draw3DLine(position,position + toY * 10, video::SColor(255, 0, 255, 0)); 	
	Engine->Driver->draw3DLine(position,position + toX * 10, video::SColor(255, 255, 0, 0));
*/

	if (!Engine->Timer->isStopped())
	{
		video::SColor moveHudColor(0xff7a69b8);
		Engine->Driver->draw2DPolygon(position2di(spacecraft->CursorPos.X * screenSize.Width, spacecraft->CursorPos.Y * screenSize.Height), 6, moveHudColor, 6);
		Engine->Driver->draw2DLine(position2di(screenSize.Width / 2, screenSize.Height / 2), position2di(spacecraft->CursorPos.X * screenSize.Width, spacecraft->CursorPos.Y * screenSize.Height), moveHudColor);
	}

}
