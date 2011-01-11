/*
 * CExplosion.cpp
 *
 *  Created on: 10 janv. 2011
 *      Author: alain
 */

#include "CExplosion.h"

CExplosion::CExplosion(vector3df position, u32 duration, f32 radius, ITexture* texture)
{
	IParticleSystemSceneNode* particleSceneNode;

	_endTime = Engine->Timer->getTime() + duration;

	node = particleSceneNode = Engine->Smgr->addParticleSystemSceneNode(false, 0, CGame::ENID_EXPLOSION);
	node->setPosition(position);

	scene::IParticleEmitter* em = particleSceneNode->createSphereEmitter(
		core::vector3df(0.0f,0.0f,0.0f),
		radius,
		core::vector3df(0.0f,0.02f,0.0f),
		100,100,
		video::SColor(0,255,255,255),
		video::SColor(0,255,255,255),
		duration,duration,360,
		core::dimension2df(40.f,40.f),
		core::dimension2df(40.f,40.f)
	);
	particleSceneNode->setEmitter(em);
	em->drop();

/*	scene::IParticleAffector* paf = particleSceneNode->createFadeOutParticleAffector(video::SColor(0,0,0,0), duration);
	particleSceneNode->addAffector(paf);
	paf->drop();*/

	node->setMaterialFlag(video::EMF_LIGHTING, false);
	node->setMaterialFlag(video::EMF_ZWRITE_ENABLE, false);
	node->setMaterialTexture(0, texture);
	node->setMaterialType(video::EMT_TRANSPARENT_VERTEX_ALPHA);

	irrklang::ISound* snd = Engine->Sound->play3D("media/sound/explosion.wav", position, false, true);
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
	if (t >= _endTime)
		markForRemoval();
}
