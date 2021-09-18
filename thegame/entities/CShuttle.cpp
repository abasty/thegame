#include "CEngine.h"
#include "CShuttle.h"
#include "CMeteor.h"
#include "CExplosion.h"

CShuttle::CShuttle() : _lastT(-12000)
{
    _automata = new CAutomata(getAutomataRecords(), this);

    IMesh *mesh = Engine->scene->getMesh("media/shuttle/shuttle01.3ds");
    Engine->scene->getMeshManipulator()->recalculateNormals(mesh);
    node = Engine->scene->addMeshSceneNode(mesh, 0, getNodeID());

    _meteorMesh = Engine->scene->getMesh("media/crates/barrel.obj");

    //	node = Engine->scene->addSphereSceneNode(10, 32);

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

    _fireTexture = Engine->Driver->getTexture("media/particles/particlegreen.bmp");

    // Create independent body and geom because we do not want the shuttle to be influenced by collision
    addBodyAndGeom(100000, ECF_INACTIVE);

    // add angular velocity
    dBodySetAngularVel(bodyID, 0, 0, 0.02);
    // add angular velocity
    dBodySetLinearVel(bodyID, 0, 0, -30);
}

CShuttle::~CShuttle()
{
    node->remove();
}

void CShuttle::step(u32 t)
{
    // As the body and the geom are independent, we must update the geom object by hand
    const dReal *bp = dBodyGetPosition(bodyID);
    dGeomSetPosition(geomID, bp[0], bp[1], bp[2]);
    const dReal *br = dBodyGetRotation(bodyID);
    dGeomSetRotation(geomID, br);

    // create new crates when needed near the shuttle
    if (t - _lastT > 200)
    {
        _lastT = t;
        matrix4 m = node->getAbsoluteTransformation();
        f32 a = _meteorPosition.randomf() * 2 * PI;
        f32 r = _meteorPosition.random(100) + 75;
        vector3df position(cos(a) * r, sin(a) * r, node->getBoundingBox().MaxEdge.Z + 10);
        m.transformVect(position);

        Engine->Level->markForAddEntity(new CMeteor(_meteorMesh, position));
    }
}

void CShuttle::collision(CEntity *e)
{
    if (e->getType() == CGame::EET_LASER)
    {
        Engine->Level->markForAddEntity(new CExplosion(
            e->node->getPosition(),
            1000,
            1,
            _fireTexture));
    }
}
