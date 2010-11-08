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

using namespace irr;
using namespace irr::core;
using namespace d3;

CMeteor::CMeteor(CMeteorFactory* theFactory, const vector3df& position) : CAutomata(theFactory->G), Factory(theFactory), ExplosionLevel(0)
{
	static const char* images[] = { "barrel01", "digrevb1", "jonb1", "jonb2", "Ozb1", "pavorb1", "santuralb1", "Wilkob1" };
	stringc texturePath;
	dMass mass;
	
	node = Engine->Smgr->addMeshSceneNode(Factory->mesh, 0, Game->getIdFromType(getType()));
	node->setPosition(position);
//	node->setScale(vector3df(0.2, 0.2, 0.2));
	node->setScale(vector3df(8, 8, 8));
	node->setUserData(this);
	
	texturePath = stringc("media/crates/") + stringc(images[Factory->R.random() % 8]) + stringc(".jpg");
	Texture = Engine->Driver->getTexture(texturePath.c_str());
	node->getMaterial(0).setTexture(0, Texture);
//	node->setMaterialFlag(video::EMF_LIGHTING, false);
	node->setMaterialFlag(video::EMF_GOURAUD_SHADING, true);
	node->setMaterialFlag(video::EMF_NORMALIZE_NORMALS, true);
	node->getMaterial(0).AmbientColor = video::SColor(0, 0, 0, 0);
	node->getMaterial(0).DiffuseColor = video::SColor(255, 255, 255, 255);
	node->getMaterial(0).SpecularColor = video::SColor(255, 255, 255, 255);
	node->getMaterial(0).Shininess = 20.0;
	//node->getMaterial(0).EmissiveColor = video::SColor(255, 0, 255, 0);
	
	//node->setDebugDataVisible(EDS_BBOX);
	
	// add a body and geom linked to it
	addBBoxPhysics(Factory->MeteorsSpaceID, (dReal) 10);

	// add angular velocity		
	dBodySetAngularVel(bodyID, Factory->R.randomf() * PI / 4, Factory->R.randomf() * PI / 4, Factory->R.randomf() * PI / 4);
	// add angular velocity		
	//dBodySetLinearVel(bodyID, 0, 0, factory->R.random(100) - 50);
	
	FinalPS = ExplodingPS = 0;
	StateTime = -1;
	DeathTime = Engine->Timer->getTime() + 60 * 1000; // time to death
	
	FireTexture = 0;
}

CMeteor::~CMeteor()
{
	if (FinalPS)
		FinalPS->remove();
}

video::ITexture* CMeteor::getFireTexture()
{
	static const char* images[] = { "particlered", "particlewhite", "particlegreen", "particlemagenta", "particlecyan" };

	if (!FireTexture)
	{
		stringc texturePath = stringc("media/particles/") + stringc(images[Factory->R.random() % 5]) + stringc(".bmp");
		FireTexture = Engine->Driver->getTexture(texturePath.c_str());
	}
	
	return FireTexture;
}

void CMeteor::addFireEffect()
{
	if (ExplodingPS)
		return;

	u32 duration = Factory->R.random(1000) + 750;

	ExplodingPS = Engine->Smgr->addParticleSystemSceneNode(false, node, 0);

	scene::IParticleEmitter* em = ExplodingPS->createBoxEmitter(
		node->getBoundingBox(), // emitter size
		core::vector3df(0.0f,0.0f,0.0f),   // initial direction
		80,100,                             // emit rate
		video::SColor(0,255,255,255),       // darkest color
		video::SColor(0,255,255,255),       // brightest color
		800,2000,0,                         // min and max age, angle
		core::dimension2df(10.f,10.f),         // min size
		core::dimension2df(10.f,10.f));        // max size
	
	ExplodingPS->setEmitter(em); // this grabs the emitter
	em->drop(); // so we can drop it here without deleting it
	
	scene::IParticleAffector* paf = ExplodingPS->createFadeOutParticleAffector();
	
	ExplodingPS->addAffector(paf); // same goes for the affector
	paf->drop();
	
//		ps->setPosition(core::vector3df(-70,60,40));
//		ps->setScale(core::vector3df(2,2,2));
	ExplodingPS->setMaterialFlag(video::EMF_LIGHTING, false);
	ExplodingPS->setMaterialFlag(video::EMF_ZWRITE_ENABLE, false);
	ExplodingPS->setMaterialTexture(0, getFireTexture());
	ExplodingPS->setMaterialType(video::EMT_TRANSPARENT_VERTEX_ALPHA);

	StateTime = Engine->Timer->getTime() + duration;
}

void CMeteor::addExplodeEffect()
{
	if (FinalPS)
		FinalPS->remove();
	node->setVisible(false);
	
	FinalDuration = Factory->R.random(500) + 750;

	FinalPS = Engine->Smgr->addParticleSystemSceneNode(false, 0, 0);
	FinalPS->setPosition(node->getPosition());
	FinalPS->setRotation(node->getRotation());

	scene::IParticleEmitter* em = FinalPS->createSphereEmitter(
		core::vector3df(0.0f,0.0f,0.0f), Factory->R.random(10) + 10,
		core::vector3df(0.0f,0.02f,0.0f),   // initial direction
		100,100,                             // emit rate
		video::SColor(0,255,255,255),       // darkest color
		video::SColor(0,255,255,255),       // brightest color
		FinalDuration,FinalDuration,360,                         // min and max age, angle
		core::dimension2df(40.f,40.f),         // min size
		core::dimension2df(40.f,40.f));        // max size
	
	FinalPS->setEmitter(em); // this grabs the emitter
	em->drop(); // so we can drop it here without deleting it
	
	scene::IParticleAffector* paf = FinalPS->createFadeOutParticleAffector(video::SColor(0,0,0,0), FinalDuration);
	
	FinalPS->addAffector(paf); // same goes for the affector
	paf->drop();
	
	FinalPS->setMaterialFlag(video::EMF_LIGHTING, false);
	FinalPS->setMaterialFlag(video::EMF_ZWRITE_ENABLE, false);
	FinalPS->setMaterialTexture(0, getFireTexture());
	FinalPS->setMaterialType(video::EMT_TRANSPARENT_VERTEX_ALPHA);

	StateTime = Engine->Timer->getTime() + FinalDuration;
	
	irrklang::ISound* snd = Engine->Sound->play3D("media/sound/explosion.wav", node->getAbsolutePosition(), false, true);
	if (snd)
	{
		snd->setMinDistance(100.0f);
		snd->setIsPaused(false);
		snd->drop();
	}
}

void CMeteor::enterState(SAutomataRecord* s, void* data) 
{
	if (s->delta == ET_COLLISION)
	{
		// TODO: The sound is played twice because two collision occur when two meteor collide
		irrklang::ISound* snd = Engine->Sound->play3D("media/sound/bidon.wav", node->getAbsolutePosition(), false, true);
		if (snd)
		{
			snd->setMinDistance(100.0f);
			snd->setIsPaused(false);
			snd->drop();
		}
		if (((CEntity*) data)->getType() == CGame::EET_METEOR)
			ExplosionLevel = ((CMeteor*) data)->ExplosionLevel + 1;
	}
	
	switch (state)
	{
		case ES_FIRED:
			addFireEffect();
			break;
		
		case ES_EXPLODED_BEGIN:
			Game->addScore(10 * ExplosionLevel);
			addExplodeEffect();
			break;
			
		case ES_EXPLODED_END:
			FinalPS->getEmitter()->setMaxParticlesPerSecond(0);
			FinalPS->getEmitter()->setMinParticlesPerSecond(0);
			StateTime = Engine->Timer->getTime() + FinalDuration;
			break;
			
		case ES_STOP:
			Factory->removeMeteor(this);
			break;
			
		default:
			break;
	}
}

void CMeteor::step(u32 t)
{
	if (Factory->hilighted == this)
	{
		node->getMaterial(0).DiffuseColor = video::SColor(0, 0, 0, 0);
		node->getMaterial(0).EmissiveColor = video::SColor(255, 0, 255, 0);
	}
	else
	{
		node->getMaterial(0).DiffuseColor = video::SColor(255, 255, 255, 255);
		node->getMaterial(0).EmissiveColor = video::SColor(0, 0, 0, 0);
	}
		
	if (t >= DeathTime)
		Factory->removeMeteor(this);
		
	if (StateTime < t)
		transition(ET_TIMEOUT, 0);
}

void CMeteor::collision(CEntity* e)
{
	CGame::E_ENTITY_TYPE type = e ? (CGame::E_ENTITY_TYPE) e->getType() : CGame::EET_UNKNOWN;
	
	switch (type)
	{
		case CGame::EET_METEOR:
		{
			CMeteor* m = (CMeteor*) e;
			if (Factory->launched == this || m->ExplodingPS)	// TODO test with m->state once #29 implemented
				transition(ET_COLLISION, e); 
			break;
		}
		
		case CGame::EET_LASER:
			Game->addScore(15);
		case CGame::EET_SHUTTLE:
			transition(ET_BIG_THING_COLLISION, e);
			break;
			
		case CGame::EET_SPACECRAFT:
			transition(ET_BIG_THING_COLLISION, e);
			break;

		default:			
			break;
	}
}

SAutomataRecord CMeteorFactory::GData[] =
{
	{ CMeteor::ES_START, CMeteor::ET_START, CMeteor::ES_START },
	{ CMeteor::ES_START, CMeteor::ET_COLLISION, CMeteor::ES_FIRED },
	{ CMeteor::ES_START, CMeteor::ET_BIG_THING_COLLISION, CMeteor::ES_EXPLODED_BEGIN },
	
	{ CMeteor::ES_FIRED, CMeteor::ET_TIMEOUT, CMeteor::ES_EXPLODED_BEGIN },
	
	{ CMeteor::ES_EXPLODED_BEGIN, CMeteor::ET_TIMEOUT, CMeteor::ES_EXPLODED_END },	

	{ CMeteor::ES_EXPLODED_END, CMeteor::ET_TIMEOUT, CMeteor::ES_STOP },	

	{ CAutomata::ES_NONE, -1, -1 },
};

CMeteorFactory::CMeteorFactory() : last_t(0)
{
	mesh = Engine->Smgr->getMesh("media/crates/barrel.obj");
	
	G = new CAutomataGraph(GData);
	selected = hilighted = launched = 0;
	MeteorsSpaceID = dHashSpaceCreate(0);
}

CMeteorFactory::~CMeteorFactory()
{
	delete G;
	// FIXME: the next line will destroy geomID before destroying all meteors => seg fault because a meteor tries to destroy again the geomID
	// But this introduces a memory leak
	// dSpaceDestroy(MeteorsSpaceID);
}

CMeteor* CMeteorFactory::addMeteor(const vector3df& position)
{
	CMeteor* meteor = new CMeteor(this, position);
	Engine->Level->addEntity(meteor);
	return meteor; 
}

void CMeteorFactory::removeMeteor(CMeteor* meteor)
{
	meteor->removeFlag = true;
	if (meteor == hilighted)
		hilighted = 0;
	if (meteor == selected)
		selected = 0;
	if (meteor == launched)
		launched = 0;
}
