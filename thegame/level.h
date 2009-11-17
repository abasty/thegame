//
// C++ class: level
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
#include "CLevel.h"

#include "meteor.h"
#include "spacecraft.h"

using namespace irr;
using namespace irr::core;
using namespace irr::scene;

using namespace d3;



class CBarrelLevel : public CLevel
{
private:
	CMeteorList* meteors;
	CSpacecraft* spacecraft;
	video::ITexture* aim;
	CMeteor* selected;
	CMeteor* hilighted;
	CMeteor* launched;
	dJointGroupID PhysicsContactGroupID;
	CRandomGenerator R;

public:
	CBarrelLevel() : CLevel()
	{
		CMeteor::mesh = 0;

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
			
		meteors = new CMeteorList();
		spacecraft = new CSpacecraft();
		
		launched = selected = hilighted = 0;
		
		meteors->last_t = -12000;		
	}
	
	~CBarrelLevel()
	{
		dJointGroupDestroy(PhysicsContactGroupID);
		delete spacecraft;
		delete meteors;
	}

	virtual bool event(const SEvent& event)
	{
		if ((event.EventType == EET_MOUSE_INPUT_EVENT && event.MouseInput.Event == EMIE_LMOUSE_PRESSED_DOWN && hilighted))
		{
			selected = hilighted;
//			dBodySetAngularVel(selected->bodyID, 20, 0, 0);
			vector3df v = (spacecraft->node->getPosition() - selected->node->getPosition()).normalize() * 3E5;  
			dBodyAddForce(selected->bodyID, v.X, v.Y, v.Z);
			launched = 0;  
			return true;
		}
		else if ((event.EventType == EET_MOUSE_INPUT_EVENT && event.MouseInput.Event == EMIE_LMOUSE_LEFT_UP && selected))
		{
			vector3df v = (spacecraft->node->getTarget() - spacecraft->node->getPosition()).normalize() * 500;  
			dBodySetLinearVel(selected->bodyID, v.X, v.Y, v.Z);
			selected->node->setVisible(true);
			launched = selected;
			selected = 0;
			return true;	
		}
		else
		{
			return false;
		}
	}
	
	static const int MaxContacts = 1;
	
	virtual void nearCallback(void *data, dGeomID o1, dGeomID o2)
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
				if (num_contacts && (launched == m1 || launched == m2 || m1->ps || m2->ps))
				{
					m1->addFireEffect(); 
					m2->addFireEffect();
				}
			}
		}
	}

	virtual void step(u32 t)
	{
		vector3df spacecraftPosition = spacecraft->node->getPosition();

		// create new crates when needed
		if (t - meteors->last_t > 200)
		{
			meteors->last_t = t;
			meteors->objects.push_back(new CMeteor(vector3df(R.random(300) - 150, R.random(300) - 150, spacecraft->node->getPosition().Z - 1000)));
		}
		
		// remove far crates or exploded ones
		for(list<CMeteor*>::Iterator iter = meteors->objects.begin(); iter != meteors->objects.end(); )
		{
			if ((*iter)->node->getPosition().getDistanceFrom(spacecraftPosition) > 1500 ||  (*iter)->exploded(t))
			{
				list<CMeteor*>::Iterator remove = iter;
				iter++;
				if (*remove == hilighted)
					hilighted = 0;
				if (*remove == selected)
					selected = 0;
				(*remove)->node->remove();
				delete *remove;
				meteors->objects.erase(remove);
			} 
			else
				iter++;
		}
		
		// stop selected if near spacecraft
		if (selected)
		{
			if (selected->node->getPosition().getDistanceFrom(spacecraftPosition) < 50)
			{
				dBodySetLinearVel(selected->bodyID, 0, 0, 0);
				dBodySetPosition(selected->bodyID, spacecraftPosition.X, spacecraftPosition.Y, spacecraftPosition.Z);
				selected->node->setVisible(false);
			}
		}
		 
		// collide all crates together and move them
		dSpaceCollide (PhysicsSpaceID, 0, &staticNearCallback);
  		dWorldQuickStep(PhysicsWorldID, Engine->FrameDeltaTimeS * Engine->Timer->getSpeed());
		dJointGroupEmpty(PhysicsContactGroupID);

		// Update irr
		for(core::list<CMeteor*>::Iterator iter = meteors->objects.begin(); iter != meteors->objects.end(); iter++)
		{
			(*iter)->updateFromBody();
			if (*iter == hilighted)
			{
				(*iter)->node->setMaterialFlag(video::EMF_LIGHTING, true);
	//			(*iter)->node->getMaterial(0).setTexture(0, 0);
			}
			else
			{
				(*iter)->node->setMaterialFlag(video::EMF_LIGHTING, false);
//				(*iter)->node->getMaterial(0).setTexture(0, (*iter)->texture);
			}
		}

		// Move spacecraft
		if (t - spacecraft->last_t > spacecraft->dt)
		{
			spacecraft->last_t = t;
			spacecraft->node->setPosition(spacecraft->node->getPosition() + spacecraft->speed * spacecraft->dt / 1000.0);
		}
		
		// compute hilighted crate
		if (!selected)
		{
			dContactGeom contact;
			dGeomID rayID = dCreateRay(0, 1000);
			vector3df from = spacecraft->node->getPosition();
			vector3df to = (spacecraft->node->getTarget() - from); //.normalize();
			dGeomRaySet(rayID, (dReal) from.X, (dReal) from.Y, (dReal) from.Z, (dReal) to.X, (dReal) to.Y, (dReal) to.Z);
			if (dCollide(rayID, (dGeomID) PhysicsSpaceID, 1, &contact, sizeof(dContactGeom)))
				hilighted = (CMeteor*) dGeomGetData(contact.g2);
			else
				hilighted = 0;
			dGeomDestroy(rayID);
		}
	}	

	virtual void draw()
	{	
		CLevel::draw();
		Engine->Driver->draw2DImage(aim, position2d<s32>(Engine->Driver->getScreenSize().Width / 2 - 16, Engine->Driver->getScreenSize().Height / 2 - 16), rect<s32>(0, 0, 31, 31), 0, video::SColor(100,255,255,255), true);
/*	 	video::SMaterial material;
	 	material.setTexture(0, 0);
        material.Lighting = false;
        material.ZBuffer = false;
	 	
		for(core::list<CMeteor*>::Iterator iter = meteors->objects.begin(); iter != meteors->objects.end(); iter++)
		{
			Engine->Driver->setMaterial(material);
			Engine->Driver->setTransform(video::ETS_WORLD, (*iter)->node->getAbsoluteTransformation());
			aabbox3df bbox = (*iter)->node->getBoundingBox();
			Engine->Driver->draw3DBox(bbox, video::SColor(255, 255, 255, 255));
			bbox.MinEdge = vector3df(-20, -20, -20);
			bbox.MaxEdge = vector3df(20, 20, 20);
			Engine->Driver->draw3DBox(bbox, video::SColor(255, 255, 255, 255));
			bbox.MinEdge = vector3df(-40, -60, -40);
			bbox.MaxEdge = vector3df(40, 60, 40);
			Engine->Driver->draw3DBox(bbox, video::SColor(255, 255, 0, 0));
		}*/
	}
		
};
