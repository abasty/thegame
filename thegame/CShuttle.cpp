#include "CEngine.h"
#include "CShuttle.h"

SAutomataDelta gShuttleAutomata[] =
{
	{ CShuttle::ES_START, CShuttle::ET_START, CShuttle::ES_START },
	{ -1, -1, -1 },	
};

CShuttle::CShuttle() : CAutomata(gShuttleAutomata)
{
	node = Engine->Smgr->addAnimatedMeshSceneNode(Engine->Smgr->getMesh("media/shuttle/Shuttle01.3DS"));
	node->setPosition(vector3df(0.0, 0.0, -5500.0));
	node->setScale(vector3df(10, 10, 10));
//	node->setRotation(vector3df(0.0, 180.0, 0.0));
 	node->setMaterialFlag(video::EMF_LIGHTING, false);
	node->getMaterial(0).setTexture(0, Engine->Driver->getTexture("media/shuttle/S01_512.jpg"));
}

CShuttle::~CShuttle()
{
	//delete 
}
