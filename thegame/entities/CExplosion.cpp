/*
 * CExplosion.cpp
 *
 *  Created on: 10 janv. 2011
 *      Author: alain
 */

#include "CExplosion.h"
#include "irrKlang.h"

CExplosion::CExplosion(vector3df position, u32 duration, f32 radius, ITexture *texture)
{
    _endTime = Engine->level->getTime() + duration;
    _middleTime = Engine->level->getTime() + duration / 2;

    node = _particleNode = Engine->scene->addParticleSystemSceneNode(false, 0, CGame::ENID_EXPLOSION);
    node->setPosition(position);

    scene::IParticleEmitter *em = _particleNode->createSphereEmitter(
        core::vector3df(0.0f, 0.0f, 0.0f),
        10,
        core::vector3df(0.0f, 0.02f, 0.0f),
        100, 100,
        video::SColor(0, 255, 255, 255),
        video::SColor(0, 255, 255, 255),
        duration / 2, duration / 2, 360,
        core::dimension2df(radius, radius),
        core::dimension2df(radius, radius));
    _particleNode->setEmitter(em);
    em->drop();

    scene::IParticleAffector *paf = _particleNode->createFadeOutParticleAffector(video::SColor(0, 0, 0, 0), duration);
    _particleNode->addAffector(paf);
    paf->drop();

    node->setMaterialFlag(video::EMF_LIGHTING, false);
    node->setMaterialFlag(video::EMF_ZWRITE_ENABLE, false);
    node->setMaterialTexture(0, texture);
    node->setMaterialType(video::EMT_TRANSPARENT_ADD_COLOR);

    // Game->playSound(Game->impactSound, 128);
    irrklang::ISound* snd = Engine->sound->play3D("media/sound/explosion.wav", position, false, true);
    if (snd)
    {
        snd->setMinDistance(100.0f);
        snd->setIsPaused(false);
        snd->drop();
    }
}

CExplosion::~CExplosion()
{
    // NOTE: As node is created by the constructor, this should never go to ~CEntity
    node->remove();
}

void CExplosion::step(u32 t)
{
    if (t >= _middleTime)
    {
        _particleNode->getEmitter()->setMaxParticlesPerSecond(0);
        _particleNode->getEmitter()->setMinParticlesPerSecond(0);
        _middleTime = -1;
    }
    if (t >= _endTime)
        markForRemoval();
}
