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

public:
	CBarrelLevel() : CLevel()
	{
		Engine->Device->getCursorControl()->setVisible(false);
		
		aim = Engine->Driver->getTexture("media/particles/aim.bmp");
		Engine->Driver->makeColorKeyTexture(aim, core::position2d<s32>(0,0));
		
		PhysicsWorldID = dWorldCreate();
		PhysicsSpaceID = dSimpleSpaceCreate(0);
	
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
		
		meteors->last_t = -12000;
	}
	
	~CBarrelLevel()
	{
		delete spacecraft;
		delete meteors;
	}
	
	virtual bool event(const SEvent& event)
	{
		if ((event.EventType == EET_MOUSE_INPUT_EVENT && event.MouseInput.Event == EMIE_LMOUSE_PRESSED_DOWN))
		{
			return true;	
		}
		else if ((event.EventType == EET_MOUSE_INPUT_EVENT && event.MouseInput.Event == EMIE_LMOUSE_LEFT_UP))
		{
			return true;	
		}
		else
		{
			return false;
		}
	}
	
	virtual void step(u32 t)
	{
		// create/remove crates when needed
		if (t - meteors->last_t > 200)
		{
			meteors->last_t = t;
			meteors->objects.push_back(new CMeteor(vector3df(Engine->random(300) - 150, Engine->random(300) - 150, spacecraft->node->getPosition().Z - 1000)));
			list<CMeteor*>::Iterator first = meteors->objects.begin();
			if ((*first)->node->getPosition().Z > spacecraft->node->getPosition().Z + 1000)
			{
				if (*first == selected)
					selected = 0;
				(*first)->node->remove();
				delete *first;
				meteors->objects.erase(first);
			}
		}
		
		// move crates
		dWorldQuickStep(PhysicsWorldID, Engine->FrameDeltaTimeS * Engine->Timer->getSpeed());
		core::list<CMeteor*>::Iterator iter;
		for(iter = meteors->objects.begin(); iter != meteors->objects.end(); iter++)
		{
			(*iter)->updateFromBody();
			(*iter)->node->setMaterialFlag(video::EMF_LIGHTING, *iter == selected);
		}

		if (t - spacecraft->last_t > spacecraft->dt)
		{
			spacecraft->last_t = t;
			spacecraft->node->setPosition(spacecraft->node->getPosition() + spacecraft->speed * spacecraft->dt / 1000.0);
		}
		
		// compute selected crate
		dContactGeom contact;
		dGeomID rayID = dCreateRay(0, 1000);
		vector3df from = spacecraft->node->getPosition();
		vector3df to = (spacecraft->node->getTarget() - from); //.normalize();
		dGeomRaySet(rayID, (dReal) from.X, (dReal) from.Y, (dReal) from.Z, (dReal) to.X, (dReal) to.Y, (dReal) to.Z);
		if (dCollide(rayID, (dGeomID) PhysicsSpaceID, 1, &contact, sizeof(dContactGeom)))
			selected = (CMeteor*) dGeomGetData(contact.g2);
		else
			selected = 0;
		dGeomDestroy(rayID);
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
