#include "CEngine.h"
#include "CShuttle.h"
#include "CMeteor.h"

CShuttle::CShuttle() : last_t(-12000)
{
	_automata = new CAutomata(getAutomataRecords(), this);

	IMesh* mesh = Engine->Smgr->getMesh("media/shuttle/shuttle01.3ds");
	Engine->Smgr->getMeshManipulator()->recalculateNormals(mesh);
	node = Engine->Smgr->addMeshSceneNode(mesh, 0, Game->getIdFromType(getType()));

	meteorMesh = Engine->Smgr->getMesh("media/crates/barrel.obj");
	
//	node = Engine->Smgr->addSphereSceneNode(10, 32);

	node->setPosition(vector3df(0.0, 0.0, -1500.0));
//	node->setScale(vector3df(2, 2, 2));
//	node->setRotation(vector3df(0.0, 180.0, 0.0));
// 	node->setMaterialFlag(video::EMF_LIGHTING, true);
// 	node->setMaterialFlag(video::EMF_GOURAUD_SHADING, false);
 	node->setMaterialFlag(video::EMF_NORMALIZE_NORMALS, true);
	node->getMaterial(0).setTexture(0, Engine->Driver->getTexture("media/shuttle/S01_512.jpg"));
	node->getMaterial(0).AmbientColor = video::SColorf(0.0, 0.0, 0.0).toSColor();
	node->getMaterial(0).DiffuseColor = video::SColorf(1.0, 1.0, 1.0).toSColor();
//	node->getMaterial(0).SpecularColor = video::SColor(255, 128, 128, 128);
//	node->getMaterial(0).Shininess = 20.0;
	
//	node->setDebugDataVisible(EDS_BBOX);

	// Create independent body and geom because we do not want the shuttle to be influenced by collision
	addBBoxPhysics(Engine->Level->PhysicsSpaceID, 100000, false);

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
	// As the body and the geom are independent, we must update the geom object by hand
	const dReal* bp = dBodyGetPosition(bodyID); 
	dGeomSetPosition(geomID, bp[0], bp[1], bp[2]);
	const dReal* br = dBodyGetRotation(bodyID);
	dGeomSetRotation(geomID, br);

	// create new crates when needed near the shuttle
	if (t - last_t > 200)
	{
		last_t = t;
		vector3df position(
			meteorPosition.random(300) - 150,
			meteorPosition.random(300) - 150,
			node->getPosition().Z + node->getTransformedBoundingBox().getExtent().Z / 2 + 10
		);
		Engine->Level->addEntity(new CMeteor(meteorMesh, position));
	}

}

void CShuttle::collision(CEntity* e)
{
	
}
