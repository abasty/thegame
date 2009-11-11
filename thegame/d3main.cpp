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

#include "CCore.h"
#include "meteor.h"
#include "spacecraft.h"

using namespace d3;
 
class CGame : public CCore
{
public:
	CMeteorList* meteors;
	CSpacecraft* spacecraft;
	video::ITexture* aim;
		
	CGame(int argc, char* argv[]);
//	~CGame();
	virtual void init(u32 t);
	virtual bool event(const SEvent& event);
	virtual void step(u32 t);
	virtual void draw();
};

CGame::CGame(int argc, char* argv[]) : CCore(argc, argv)
{
	for (int i = 0; i < 1000; i++)
		printf("%u\n", random() % 100);
}

void CGame::init(u32 t)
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
	CCore::draw();
//	Driver->draw2DPolygon(position2di(Driver->getScreenSize().Width / 2, Driver->getScreenSize().Height / 2), 5, video::SColor(128, 255, 0, 0), 20);
	Driver->draw2DImage(aim, position2d<s32>(Driver->getScreenSize().Width / 2 - 16, Driver->getScreenSize().Height / 2 - 16), rect<s32>(0, 0, 31, 31), 0, video::SColor(100,255,255,255), true);
}

int main (int argc, char **argv)
{
	printf("d3cpp with cpp extensions\n");
	D3 = new CGame(argc, argv);
	D3->run();
	delete D3;

	return EXIT_SUCCESS;
}
