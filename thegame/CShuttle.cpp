#include "CEngine.h"
#include "CShuttle.h"

SAutomataDelta gShuttleAutomata[] =
{
	{ CShuttle::ES_START, CShuttle::ET_START, CShuttle::ES_START },
	{ -1, -1, -1 },	
};

CShuttle::CShuttle() : CAutomata(gShuttleAutomata)
{
	IMesh* mesh = Engine->Smgr->getMesh("media/shuttle/shuttle01.3ds");
	node = Engine->Smgr->addMeshSceneNode(mesh);

	node->setPosition(vector3df(0.0, 0.0, -1500.0));
//	node->setScale(vector3df(2, 2, 2));
//	node->setRotation(vector3df(0.0, 180.0, 0.0));
 	node->setMaterialFlag(video::EMF_LIGHTING, false);
	node->getMaterial(0).setTexture(0, Engine->Driver->getTexture("media/shuttle/S01_512.jpg"));
	
//	node->setDebugDataVisible(EDS_BBOX);

	// add a body and geom
	node->updateAbsolutePosition();
	const core::vector3df boundingBoxExtent = node->getTransformedBoundingBox().getExtent();
	geomID = dCreateBox(Engine->Level->PhysicsSpaceID, (dReal) boundingBoxExtent.X, (dReal) boundingBoxExtent.Y, (dReal) boundingBoxExtent.Z);
	dMass mass;
	dMassSetBoxTotal(&mass, (dReal) 100000, (dReal) boundingBoxExtent.X, (dReal) boundingBoxExtent.Y, (dReal) boundingBoxExtent.Z);
	addBody(&mass);

	// add angular velocity		
	dBodySetAngularVel(bodyID, 0, 0, 0.02);
	// add angular velocity		
	dBodySetLinearVel(bodyID, 0, 0, -30);
}

CShuttle::~CShuttle()
{
}

void CShuttle::step(u32 t)
{
}

void CShuttle::collision(CEntity* e)
{
	
}
