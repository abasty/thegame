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

public:
	CBarrelLevel() : CLevel()
	{
		Engine->Device->getCursorControl()->setVisible(false);
		
		aim = Engine->Driver->getTexture("media/particles/aim.bmp");
		Engine->Driver->makeColorKeyTexture(aim, core::position2d<s32>(0,0));	
		
		PhysicsWorldID = dWorldCreate();
	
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
	}
	
	~CBarrelLevel()
	{
		delete spacecraft;
		delete meteors;
	}
	
	virtual void step(u32 t)
	{
		if (t - meteors->last_t > 200)
		{
			meteors->last_t = t;
			meteors->objects.push_back(new CMeteor(vector3df(Engine->random(300) - 150, Engine->random(300) - 150, spacecraft->node->getPosition().Z - 1000)));
			list<CMeteor*>::Iterator first = meteors->objects.begin();
			if ((*first)->node->getPosition().Z > spacecraft->node->getPosition().Z + 1000)
			{
				(*first)->node->remove();
				delete *first;
				meteors->objects.erase(first);
			}
		}
		
		dWorldQuickStep(PhysicsWorldID, Engine->FrameDeltaTimeS * Engine->Timer->getSpeed());
		core::list<CMeteor*>::Iterator iter;
		for(iter = meteors->objects.begin(); iter != meteors->objects.end(); iter++)
			(*iter)->updateFromBody();

		if (t - spacecraft->last_t > spacecraft->dt)
		{
			spacecraft->last_t = t;
			spacecraft->node->setPosition(spacecraft->node->getPosition() + spacecraft->speed * spacecraft->dt / 1000.0);
		}
	
	}	

	virtual void draw()
	{	
		CLevel::draw();
		Engine->Driver->draw2DImage(aim, position2d<s32>(Engine->Driver->getScreenSize().Width / 2 - 16, Engine->Driver->getScreenSize().Height / 2 - 16), rect<s32>(0, 0, 31, 31), 0, video::SColor(100,255,255,255), true);
	}
		
};
