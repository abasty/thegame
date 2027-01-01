//
// C++ Implementation: CMeteor
//
// Description:
//
//
// Author: Alain Basty <alain.basty@free.fr>, (C) 2009
//
// Copyright: See COPYING file that comes with this distribution
//
//

#include "CGame.h"
#include "CMeteor.h"
#include "CExplosion.h"

using namespace irr;
using namespace irr::core;

CMeteorShared *CMeteor::shared = 0;

CMeteor::CMeteor(IMesh *mesh, const vector3df &position) : _explosionLevel(0)
{
    static const char *images[] = {"barrel01", "digrevb1", "jonb1", "jonb2", "Ozb1", "pavorb1", "santuralb1", "Wilkob1"};
    stringc texturePath;
    dMass mass;

    node = Engine->scene->addMeshSceneNode(mesh, 0, getNodeID());
    node->setPosition(position);
    //	node->setScale(vector3df(0.2, 0.2, 0.2));
    node->setScale(vector3df(8, 8, 8));

    texturePath = stringc("media/crates/") + stringc(images[shared->_random.random() % 8]) + stringc(".jpg");
    _texture = Engine->driver->getTexture(texturePath.c_str());
    node->getMaterial(0).setTexture(0, _texture);
    //	node->setMaterialFlag(video::EMF_LIGHTING, false);
    node->setMaterialFlag(video::EMF_GOURAUD_SHADING, true);
    node->setMaterialFlag(video::EMF_NORMALIZE_NORMALS, true);
    node->getMaterial(0).AmbientColor = video::SColor(0, 0, 0, 0);
    node->getMaterial(0).DiffuseColor = video::SColor(255, 255, 255, 255);
    node->getMaterial(0).SpecularColor = video::SColor(255, 255, 255, 255);
    node->getMaterial(0).Shininess = 20.0;
    //node->getMaterial(0).EmissiveColor = video::SColor(255, 0, 255, 0);

    node->setMaterialFlag(video::EMF_NORMALIZE_NORMALS, true);
    //node->setDebugDataVisible(EDS_BBOX);

    // add a body and geom linked to it
    addBodyAndGeom((dReal)10, ECF_ACTIVE);

    // add angular velocity
    dBodySetAngularVel(bodyID, shared->_random.randomf() * PI / 4, shared->_random.randomf() * PI / 4, shared->_random.randomf() * PI / 4);
    //	dBodySetLinearVel(bodyID, 0, 0, factory->R.random(100) - 50);

    _fireEffect = 0;
    _endTime = Engine->level->getTime() + 60 * 1000; // time to death

    _fireTexture = 0;

    state = ES_ALIVE;
}

CMeteor::~CMeteor()
{
    node->remove();
}

video::ITexture *CMeteor::getFireTexture()
{
    static const char *images[] = {"particlered", "particlewhite", "particlegreen", "particlemagenta", "particlecyan"};

    if (!_fireTexture)
    {
        stringc texturePath = stringc("media/particles/") + stringc(images[shared->_random.random() % 5]) + stringc(".bmp");
        _fireTexture = Engine->driver->getTexture(texturePath.c_str());
    }

    return _fireTexture;
}

void CMeteor::addFireEffect()
{
    if (_fireEffect)
        return;

    u32 duration = shared->_random.random(1000) + 750;
    _endTime = Engine->level->getTime() + duration;

    _fireEffect = Engine->scene->addParticleSystemSceneNode(false, node, 0);

    scene::IParticleEmitter *em = _fireEffect->createBoxEmitter(
        node->getBoundingBox(),            // emitter size
        core::vector3df(0.0f, 0.0f, 0.0f), // initial direction
        80, 100,                           // emit rate
        video::SColor(0, 255, 255, 255),   // darkest color
        video::SColor(0, 255, 255, 255),   // brightest color
        800, 2000, 0,                      // min and max age, angle
        core::dimension2df(10.f, 10.f),    // min size
        core::dimension2df(10.f, 10.f));   // max size

    _fireEffect->setEmitter(em); // this grabs the emitter
    em->drop();                  // so we can drop it here without deleting it

    scene::IParticleAffector *paf = _fireEffect->createFadeOutParticleAffector();
    _fireEffect->addAffector(paf); // same goes for the affector
    paf->drop();

    _fireEffect->setMaterialFlag(video::EMF_LIGHTING, false);
    _fireEffect->setMaterialFlag(video::EMF_ZWRITE_ENABLE, false);
    _fireEffect->setMaterialTexture(0, getFireTexture());
    _fireEffect->setMaterialType(video::EMT_TRANSPARENT_VERTEX_ALPHA);
}

void CMeteor::enterState(const E_STATE s, const E_TRANSITION t, void *data)
{
    state = s;
    if (t == ET_SMALL_COLLISION)
    {
        // FIXME: The sound is played twice because two collision occur when two meteor collide
        irrklang::ISound *snd = Engine->sound->play3D("media/sound/bidon.wav", node->getAbsolutePosition(), false, true);
        if (snd)
        {
            snd->setMinDistance(100.0f);
            snd->setIsPaused(false);
            snd->drop();
        }

        // Game->playSound(Game->bidonSound, 128);

        if (((CEntity *)data)->getType() == CGame::EET_METEOR)
            _explosionLevel = ((CMeteor *)data)->_explosionLevel + 1;
    }

    switch (state)
    {
    case ES_ALIVE:
        break;

    case ES_FIRED:
        addFireEffect();
        break;

    case ES_EXPLODED:
        // TODO: score should be handled by the spacecraft I think
        Game->addScore(10 * _explosionLevel);
        Engine->level->markForAddEntity(new CExplosion(
            node->getPosition(),
            shared->_random.random(500) + 750,
            40, //shared->explosionGenerator.random(20) + 20,
            getFireTexture()));

    case ES_DIED:
        markForRemoval();
        break;

    default:
        break;
    }
}

void CMeteor::transition(const E_TRANSITION t, void *data)
{
    if (state == ES_ALIVE)
    {
        if (t == ET_SMALL_COLLISION)
            enterState(ES_FIRED, t, data);
        else if (t == ET_BIG_COLLISION)
            enterState(ES_EXPLODED, t, data);
        else if (t == ET_END_TIME_REACHED)
            enterState(ES_DIED, t, data);
    }
    else if (state == ES_FIRED)
    {
        if (t == ET_END_TIME_REACHED)
            enterState(ES_EXPLODED, t, data);
    }
    else if (state == ES_EXPLODED)
    {
        enterState(ES_DIED, t, data);
    }
    else
    {
        /* error */
    }
}

void CMeteor::step(u32 t)
{
    if (t >= _endTime)
        transition(ET_END_TIME_REACHED);
}

void CMeteor::collision(CEntity *e)
{
    CGame::E_ENTITY_TYPE type = e ? (CGame::E_ENTITY_TYPE)e->getType() : CGame::EET_UNKNOWN;

    switch (type)
    {
    case CGame::EET_METEOR:
        transition(ET_SMALL_COLLISION, e);
        break;

    case CGame::EET_LASER:
        Game->addScore(15);
        transition(ET_BIG_COLLISION, e);
        break;

    case CGame::EET_SHUTTLE:
        transition(ET_BIG_COLLISION, e);
        break;

    case CGame::EET_SPACECRAFT:
        transition(ET_BIG_COLLISION, e);
        break;

    default:
        break;
    }
}
