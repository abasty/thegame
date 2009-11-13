//
// C++ Implementation: D3
//
// Description: 
//
//
// Author: Alain Basty <alain.basty@free.fr>, (C) 2008
//
// Copyright: See COPYING file that comes with this distribution
//
//

#include "CEngine.h"
#include "meteor.h"
#include "spacecraft.h"

using namespace d3;
 
class CGame : public CEngine
{
public:
	CMeteorList* meteors;
	CSpacecraft* spacecraft;
	video::ITexture* aim;
		
	CGame(int argc, char* argv[]);
	virtual ~CGame();
	virtual bool event(const SEvent& event);
	virtual void step(u32 t);
	virtual void draw();
};

CGame::CGame(int argc, char* argv[]) : CEngine(argc, argv)
{
	Device->getCursorControl()->setVisible(false);
	
	aim = Driver->getTexture("media/particles/aim.bmp");
	Driver->makeColorKeyTexture(aim, core::position2d<s32>(0,0));	
	
	SkyBox = Smgr->addSkyBoxSceneNode(
		Driver->getTexture("media/skybox/sky.jpg"),
		Driver->getTexture("media/skybox/sky.jpg"),
		Driver->getTexture("media/skybox/sky.jpg"),
		Driver->getTexture("media/skybox/sky.jpg"),
		Driver->getTexture("media/skybox/sky_front.jpg"),
		Driver->getTexture("media/skybox/sky.jpg")
	);
		
	meteors = new CMeteorList();
	spacecraft = new CSpacecraft();
}

CGame::~CGame()
{
	delete spacecraft;
	delete meteors;
}

bool CGame::event(const SEvent& event)
{
	switch (event.EventType)
	{
		case EET_MOUSE_INPUT_EVENT:
			return false;
			break;
		
		case EET_KEY_INPUT_EVENT:
		{
			if (event.KeyInput.Key == 27)
				Device->closeDevice();
			return true;
		}

		default:
			return false;
			break;
	}
	
	return false;
}

void CGame::step(u32 t)
{
	if (t - meteors->last_t > 200)
	{
		meteors->last_t = t;
		meteors->objects.push_back(new CMeteor(vector3df(random(300) - 150, random(300) - 150, spacecraft->node->getPosition().Z - 1000)));
		list<CMeteor*>::Iterator first = meteors->objects.begin();
		if ((*first)->node->getPosition().Z > spacecraft->node->getPosition().Z + 1000)
		{
			(*first)->node->remove();
			delete *first;
			meteors->objects.erase(first);
		}
	}
	
	if (t - spacecraft->last_t > spacecraft->dt)
	{
		spacecraft->last_t = t;
		spacecraft->node->setPosition(spacecraft->node->getPosition() + spacecraft->speed * spacecraft->dt / 1000.0);
	}

/*
	// Run ODE integrator (i.e. move ODE bodies) and update irrlicht nodes (+ associated ODE geometries or done in updateGeoms?)
	if (PhysicsWorldID)
		dWorldQuickStep(PhysicsWorldID, FrameDeltaTimeS * Timer->getSpeed());
	// Update irrlicht nodes from bodies. Also update geometries associated with bodies
	updateNodes();
	
	// Update bones in irrlicht nodes
	updateBones();
	
	// Update geometries associated with irrlicth nodes and bones
	updateGeoms();

	// TODO: Collision detection. This will update again irrlicht nodes (avoiding collision, create FX, call collision callbacks, etc)
	if (PhysicsHitboxesSpaceID)
		dSpaceCollide(PhysicsHitboxesSpaceID, 0, &CCore::hitboxesCallback);
		
*/
}

void CGame::draw()
{	
	CEngine::draw();
	Driver->draw2DImage(aim, position2d<s32>(Driver->getScreenSize().Width / 2 - 16, Driver->getScreenSize().Height / 2 - 16), rect<s32>(0, 0, 31, 31), 0, video::SColor(100,255,255,255), true);
}

int main (int argc, char **argv)
{
	Engine = new CGame(argc, argv);
	Engine->run();
	delete Engine;

	return EXIT_SUCCESS;
}
