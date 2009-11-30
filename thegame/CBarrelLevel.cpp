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

#include "irrlicht.h"
#include "CEngine.h"
#include "CGame.h"
#include "CBarrelLevel.h"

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
	PhysicsSpaceID = dHashSpaceCreate(0);
	PhysicsContactGroupID = dJointGroupCreate(0);

	SkyBox = Engine->Smgr->addSkyBoxSceneNode(
		Engine->Driver->getTexture("media/skybox/sky.jpg"),
		Engine->Driver->getTexture("media/skybox/sky.jpg"),
		Engine->Driver->getTexture("media/skybox/sky.jpg"),
		Engine->Driver->getTexture("media/skybox/sky.jpg"),
		Engine->Driver->getTexture("media/skybox/sky_front.jpg"),
		Engine->Driver->getTexture("media/skybox/sky.jpg")
	);
		
	meteors = new CMeteorFactory();
	spacecraft = new CSpacecraft();
	shuttle = new CShuttle();
	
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
}

bool CBarrelLevel::event(const SEvent& event)
{
	if ((event.EventType == EET_MOUSE_INPUT_EVENT && event.MouseInput.Event == EMIE_LMOUSE_PRESSED_DOWN && meteors->hilighted))
	{
		meteors->selected = meteors->hilighted;
//			dBodySetAngularVel(meteors->selected->bodyID, 20, 0, 0);
		vector3df v = (spacecraft->camera->getPosition() - meteors->selected->node->getPosition()).normalize() * 3E5;  
		dBodyAddForce(meteors->selected->bodyID, v.X, v.Y, v.Z);
		meteors->launched = 0;  
		return true;
	}
	else if ((event.EventType == EET_MOUSE_INPUT_EVENT && event.MouseInput.Event == EMIE_LMOUSE_LEFT_UP && meteors->selected))
	{
		vector3df v = (spacecraft->camera->getTarget() - spacecraft->camera->getPosition()).normalize() * 500;  
		dBodySetLinearVel(meteors->selected->bodyID, v.X, v.Y, v.Z);
		meteors->selected->node->setVisible(true);
		meteors->launched = meteors->selected;
		meteors->selected = 0;
		return true;	
	}
	else
	{
		return false;
	}
}

void CBarrelLevel::nearCallback(void *data, dGeomID o1, dGeomID o2)
{
	if (dGeomIsSpace(o1) || dGeomIsSpace(o2))
	{
		// colliding a space with something
		dSpaceCollide2(o1, o2, data, &staticNearCallback);
		// collide all geoms internal to the space(s)
		if (dGeomIsSpace(o1))
			dSpaceCollide((dSpaceID) o1, data, &staticNearCallback);
		if (dGeomIsSpace(o2))
			dSpaceCollide((dSpaceID) o2, data, &staticNearCallback);
	}
	else
	{
		dBodyID b1 = dGeomGetBody(o1);
		dBodyID b2 = dGeomGetBody(o2);
		if (b1 && b2) // && dAreConnectedExcluding(b1, b2, dJointTypeContact))
		{
			dContact contacts[MaxContacts];
			// colliding two non-space geoms, so generate contact
			// points between o1 and o2
			for(int i = 0; i < MaxContacts; i++)
			{		
				contacts[i].surface.mode = dContactBounce | dContactSoftCFM;
				contacts[i].surface.mu = dInfinity;
				contacts[i].surface.bounce = 0;
				contacts[i].surface.bounce_vel = 0.1;
				contacts[i].surface.soft_cfm = 1;
			}
			int num_contacts = dCollide (o1, o2, MaxContacts, &contacts[0].geom, sizeof(contacts[0]));
			// add these contacts points to the simulation
			for(int i = 0; i < num_contacts; i++)
			{
				dJointID c = dJointCreateContact(PhysicsWorldID, PhysicsContactGroupID, &contacts[i]);
				dJointAttach(c, b1, b2);
			}

			CMeteor* m1 = (CMeteor*) dBodyGetData(b1);
			CMeteor* m2 = (CMeteor*) dBodyGetData(b2);
			if (num_contacts && (meteors->launched == m1 || meteors->launched == m2 || m1->ps || m2->ps))
			{
				m1->delta(CMeteor::ET_COLLISION, m2); 
				m2->delta(CMeteor::ET_COLLISION, m1);
			}
			
/*			if (num_contacts)
			{
				CMeteor* m1 = (CMeteor*) dBodyGetData(b1);
				CMeteor* m2 = (CMeteor*) dBodyGetData(b2);
				
				if (meteors->launched == m1 || m1->ps)
				{
					m2->explosionLevel = m1->explosionLevel + 1;
					m1->delta(CMeteor::ET_COLLISION); 
					m2->delta(CMeteor::ET_COLLISION);
				}

				if (meteors->launched == m2 || m2->ps)
				{
					m1->explosionLevel = m2->explosionLevel + 1;
					m1->delta(CMeteor::ET_COLLISION); 
					m2->delta(CMeteor::ET_COLLISION);
				}
			}*/
		}
	}
}

void CBarrelLevel::step(u32 t)
{
	vector3df spacecraftPosition = spacecraft->camera->getPosition();

	// create new crates when needed near the shuttle
	if (t - meteors->last_t > 200)
	{
		meteors->last_t = t;
		meteors->addMeteor(vector3df(R.random(300) - 150, R.random(300) - 150, shuttle->node->getPosition().Z + shuttle->node->getTransformedBoundingBox().getExtent().Z / 2));
	}
	
	for(list<CMeteor*>::Iterator iter = meteors->objects.begin(); iter != meteors->objects.end(); iter++)
	{
/*		if ((*iter)->node->getPosition().getDistanceFrom(spacecraftPosition) > 1500)
			meteors->removeMeteor(*iter);
		else
			(*iter)->step(t);*/
		(*iter)->step(t);
	}
	
	meteors->purge();
			
	// stop meteors->selected if near spacecraft
	if (meteors->selected)
	{
		if (meteors->selected->node->getPosition().getDistanceFrom(spacecraftPosition) < 50)
		{
			dBodySetLinearVel(meteors->selected->bodyID, 0, 0, 0);
			dBodySetPosition(meteors->selected->bodyID, spacecraftPosition.X, spacecraftPosition.Y, spacecraftPosition.Z);
			meteors->selected->node->setVisible(false);
		}
	}
	 
	// collide all crates together and apply collision forces to them
	dSpaceCollide (PhysicsSpaceID, 0, &staticNearCallback);
	// simulation step
	dWorldQuickStep(PhysicsWorldID, Engine->dt_s * Engine->Timer->getSpeed());
	dJointGroupEmpty(PhysicsContactGroupID);

	// Update irr
	for(core::list<CMeteor*>::Iterator iter = meteors->objects.begin(); iter != meteors->objects.end(); iter++)
	{
		(*iter)->updateFromBody();
		(*iter)->node->setMaterialFlag(video::EMF_LIGHTING, *iter == meteors->hilighted);
	}
	
	shuttle->updateFromBody();

	// Move spacecraft
	spacecraft->step(t);
	
	// compute hilighted crate
	if (!meteors->selected)
	{
		dContactGeom contact;
		dGeomID rayID = dCreateRay(0, 1000);
		vector3df from = spacecraft->camera->getPosition();
		vector3df to = (spacecraft->camera->getTarget() - from); //.normalize();
		dGeomRaySet(rayID, (dReal) from.X, (dReal) from.Y, (dReal) from.Z, (dReal) to.X, (dReal) to.Y, (dReal) to.Z);
		if (dCollide(rayID, (dGeomID) PhysicsSpaceID, 1, &contact, sizeof(dContactGeom)))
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
}

