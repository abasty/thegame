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

#include "CRotativeFaceSceneNode.h"

using namespace irr;
using namespace irr::core;
using namespace irr::scene;

using namespace d3;

CBarrelLevel::CBarrelLevel() : CLevel()
{
	Engine->Device->getCursorControl()->setVisible(false);
	
	aim = Engine->Driver->getTexture("media/particles/aim.bmp");
	Engine->Driver->makeColorKeyTexture(aim, core::position2d<s32>(0,0));
	
	PhysicsWorldID = dWorldCreate();
	PhysicsSpaceID = dSimpleSpaceCreate(0);
	PhysicsContactGroupID = dJointGroupCreate(0);

	SkyBox = Engine->Smgr->addSkyBoxSceneNode(
		Engine->Driver->getTexture("media/skybox/sky.jpg"),
		Engine->Driver->getTexture("media/skybox/sky.jpg"),
		Engine->Driver->getTexture("media/skybox/sky.jpg"),
		Engine->Driver->getTexture("media/skybox/sky_front.jpg"),
		Engine->Driver->getTexture("media/skybox/sky.jpg"),
		Engine->Driver->getTexture("media/skybox/sky.jpg")
	);
	
	Engine->Smgr->setAmbientLight(video::SColorf(1, 1, 1));
	ILightSceneNode* lightNode = Engine->Smgr->addLightSceneNode(0, vector3df(0, 0, 0), video::SColorf(1, 1, 1), 10000);
	lightNode->setLightType(video::ELT_DIRECTIONAL);
	lightNode->setRotation(vector3df(0, 120, 0));
	
//	lightNode->getLightData().Attenuation = vector3df(1.0f, 1.0f / 10000, 1.0f / (10000 * 10000)); 
		
	meteors = new CMeteorFactory();
	spacecraft = new CSpacecraft();
	shuttle = new CShuttle();
	laser = 0;
	
	meteors->last_t = -12000;
	
	irrklang::ISound* snd = Engine->Sound->play2D("media/sound/electroscape1.ogg", true, false, true);
	if (snd)
	{
		snd->setVolume(0.1);
		snd->drop();
	}
	
	ScoreFont = Engine->Env->getFont("media/fonts/lcd28.xml");		
}

CBarrelLevel::~CBarrelLevel()
{
	dJointGroupDestroy(PhysicsContactGroupID);
	delete spacecraft;
	delete meteors;
	delete shuttle;
	delete laser;
}

bool CBarrelLevel::event(const SEvent& event)
{
	if ((event.EventType == EET_MOUSE_INPUT_EVENT && event.MouseInput.Event == EMIE_LMOUSE_PRESSED_DOWN && meteors->hilighted))
	{
		meteors->selected = meteors->hilighted;
//			dBodySetAngularVel(meteors->selected->bodyID, 20, 0, 0);
		vector3df v = (spacecraft->node->getPosition() - meteors->selected->node->getPosition()).normalize() * 3E5;
		dBodyAddForce(meteors->selected->bodyID, v.X, v.Y, v.Z);
		meteors->launched = 0;  
		return true;
	}
	else if ((event.EventType == EET_MOUSE_INPUT_EVENT && event.MouseInput.Event == EMIE_LMOUSE_LEFT_UP && meteors->selected))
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
//	else if ((event.EventType == EET_MOUSE_INPUT_EVENT && event.MouseInput.Event == EMIE_RMOUSE_PRESSED_DOWN && !laser))
	else if ((event.EventType == EET_MOUSE_INPUT_EVENT && (event.MouseInput.Event == EMIE_RMOUSE_PRESSED_DOWN || event.MouseInput.Event == EMIE_RMOUSE_LEFT_UP)))
	{
		spacecraft->laser->setVisible(event.MouseInput.Event == EMIE_RMOUSE_PRESSED_DOWN);
		
		if (event.MouseInput.Event == EMIE_RMOUSE_PRESSED_DOWN)
		{
			laser = new CLaser(spacecraft->node->getPosition());
			vector3df v = (spacecraft->camera->getTarget() - spacecraft->camera->getPosition()).normalize() * 300;
			dBodySetLinearVel(laser->bodyID, v.X, v.Y, v.Z);
		}

		if (event.MouseInput.Event == EMIE_RMOUSE_PRESSED_DOWN)
		{
			ISceneNode* node = new COrientedBillboardSceneNode(Game->Smgr->getRootSceneNode(), Game->Smgr, 0, spacecraft->node->getAbsolutePosition() + vector3df(0, 0, -100), dimension2df(2, 50));
			node->setRotation( spacecraft->node->getRotation());
/*			node->getMaterial(0).setTexture(0, Engine->Driver->getTexture("laser/laser-blue-green.png"));
			node->getMaterial(0).MaterialTypeParam = 0.001;
		 	node->setMaterialType(video::EMT_TRANSPARENT_ALPHA_CHANNEL);*/

//		 	node->setDebugDataVisible(0xFFFFFFFF);
		}

		return true;	
	}
	else
	{
		return false;
	}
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
	int num_contacts = dCollide (o1, o2, MaxContacts, &contacts[0].geom, sizeof(contacts[0]));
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
	vector3df spacecraftPosition = spacecraft->node->getPosition();

	// create new crates when needed near the shuttle // TODO call step() on meteor factory ?
	if (t - meteors->last_t > 200)
	{
		meteors->last_t = t;
		meteors->addMeteor(vector3df(R.random(300) - 150, R.random(300) - 150, shuttle->node->getPosition().Z + shuttle->node->getTransformedBoundingBox().getExtent().Z / 2 + 10));
	}
	
	// TODO Move spacecraft
	spacecraft->step(t);
	
	// TODO: call step for all entities, move to engine
	for(list<CMeteor*>::Iterator iter = meteors->objects.begin(); iter != meteors->objects.end(); iter++)
		(*iter)->step(t);
	
	// TODO: Create an entity factory in the level and purge it after step()
	meteors->purge();
	
	if (laser)
	{
		laser->step(t);
		if (laser->removeFlag)
		{
			delete laser;
			laser = 0;
		}
	}
	
	shuttle->step(t);
			
	// stop meteors->selected if near spacecraft TODO: move to CMeteor step
	if (meteors->selected)
	{
		if (meteors->selected->node->getPosition().getDistanceFrom(spacecraftPosition) < 50)
		{
			dBodySetLinearVel(meteors->selected->bodyID, 0, 0, 0);
			dBodySetPosition(meteors->selected->bodyID, spacecraftPosition.X, spacecraftPosition.Y, spacecraftPosition.Z);
			meteors->selected->node->setVisible(false);
		}
	}
	 
	//  
	// collide all crates together and apply collision forces to them
	// TODO: move standard collision code to engine
	dSpaceCollide(meteors->MeteorsSpaceID, 0, &staticNearCallback);
	dSpaceCollide2((dGeomID) meteors->MeteorsSpaceID, shuttle->geomID, 0, &staticNearCallback);
	// simulation step TODO: move to engine
	dWorldQuickStep(PhysicsWorldID, Engine->dt_s * Engine->Timer->getSpeed());
	dJointGroupEmpty(PhysicsContactGroupID);

	// TODO Update irr (all entities that have a body) => Engine->updateEntitiesFromBodies()
	for(core::list<CMeteor*>::Iterator iter = meteors->objects.begin(); iter != meteors->objects.end(); iter++)
	{
		(*iter)->updateFromBody();
//		(*iter)->node->setMaterialFlag(video::EMF_LIGHTING, *iter == meteors->hilighted); // TODO move to CMeteor automata code
	}
	
	// TODO: see above comment 
	shuttle->updateFromBody();

	if (laser)
		laser->updateFromBody();	

	// compute hilighted crate
	if (!meteors->selected)
	{
		dContactGeom contact;
		dGeomID rayID = dCreateRay(0, 1000);
		vector3df from = spacecraft->node->getPosition();

		matrix4 m;
		m.setRotationDegrees(spacecraft->node->getRotation());		// get the rotation matrix of the node
		     
		vector3df target = vector3df(0, 0, 1);			// look forward node relative
		m.transformVect(target);						// look forward after applying the node rotation matrix
		target = target.normalize();

//		vector3df to = (spacecraft->camera->getTarget() - from); //.normalize();
		vector3df to = from + target * 1000000;
		dGeomRaySet(rayID, (dReal) from.X, (dReal) from.Y, (dReal) from.Z, (dReal) to.X, (dReal) to.Y, (dReal) to.Z);
		dGeomRaySetClosestHit(rayID, 1);
		if (dCollide(rayID, (dGeomID) meteors->MeteorsSpaceID, 1, &contact, sizeof(dContactGeom)))
			meteors->hilighted = (CMeteor*) dGeomGetData(contact.g2);
		else
			meteors->hilighted = 0;
		dGeomDestroy(rayID);
	}
}	

void CBarrelLevel::draw()
{
	CLevel::draw();
	core::dimension2d<s32> screenSize = Engine->Driver->getScreenSize();
	 	
	Engine->Driver->draw2DImage(aim, position2d<s32>(screenSize.Width / 2 - 16,screenSize.Height / 2 - 16), rect<s32>(0, 0, 31, 31), 0, video::SColor(100,255,255,255), true);

	wchar_t scoreStr[64];
	swprintf(scoreStr, 64, L"SCORE: %07u", Game->score);
	core::dimension2d<s32> scoreSize = ScoreFont->getDimension(scoreStr);
	ScoreFont->draw(scoreStr, core::rect<s32>(0, screenSize.Height - scoreSize.Height, 0, 0), video::SColor(200,255,255,255));

	swprintf(scoreStr, 64, L"RECORD: %07u", Game->record);
	scoreSize = ScoreFont->getDimension(scoreStr);
	ScoreFont->draw(scoreStr, core::rect<s32>(screenSize.Width - scoreSize.Width, screenSize.Height - scoreSize.Height, 0, 0), video::SColor(200,255,255,255));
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
	video::SColor moveHudColor(0xff7a69b8);
	Engine->Driver->draw2DPolygon(position2di(spacecraft->CursorPos.X * screenSize.Width, spacecraft->CursorPos.Y * screenSize.Height), 6, moveHudColor, 6);
	Engine->Driver->draw2DLine(position2di(screenSize.Width / 2, screenSize.Height / 2), position2di(spacecraft->CursorPos.X * screenSize.Width, spacecraft->CursorPos.Y * screenSize.Height), moveHudColor);

}
