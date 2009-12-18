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

CMeteor::CMeteor(CMeteorFactory* theFactory, const vector3df& position) : IAutomata(theFactory->G), factory(theFactory), explosionLevel(0)
{
	static const char* images[] = { "barrel01", "digrevb1", "jonb1", "jonb2", "Ozb1", "pavorb1", "santuralb1", "Wilkob1" };
	stringc texturePath;
	dMass mass;
	
	node = Engine->Smgr->addMeshSceneNode(factory->mesh);
	node->setPosition(position);
//	node->setScale(vector3df(0.2, 0.2, 0.2));
	node->setScale(vector3df(8, 8, 8));
	
	texturePath = stringc("media/crates/") + stringc(images[factory->R.random() % 8]) + stringc(".jpg");
	texture = Engine->Driver->getTexture(texturePath.c_str());
	node->getMaterial(0).setTexture(0, texture);
//	node->setMaterialFlag(video::EMF_LIGHTING, false);
	node->setMaterialFlag(video::EMF_GOURAUD_SHADING, true);
	node->setMaterialFlag(video::EMF_NORMALIZE_NORMALS, true);
	node->getMaterial(0).AmbientColor = video::SColor(0, 0, 0, 0);
	node->getMaterial(0).DiffuseColor = video::SColor(255, 255, 255, 255);
	node->getMaterial(0).SpecularColor = video::SColor(255, 255, 255, 255);
	node->getMaterial(0).Shininess = 20.0;
	//node->getMaterial(0).EmissiveColor = video::SColor(255, 0, 255, 0);
	
	//node->setDebugDataVisible(EDS_BBOX);
	
	// add a body and geom
	addBBoxBody(factory->MeteorsSpaceID, (dReal) 10);

	// add angular velocity		
	dBodySetAngularVel(bodyID, factory->R.randomf() * PI / 4, factory->R.randomf() * PI / 4, factory->R.randomf() * PI / 4);
	// add angular velocity		
	//dBodySetLinearVel(bodyID, 0, 0, factory->R.random(100) - 50);
	
	final = ps = 0;
	stateTime = -1;
	deathTime = Engine->Timer->getTime() + 60 * 1000; // time to death
	
	fireTexture = 0;
}

CMeteor::~CMeteor()
{
	if (final)
		final->remove();
}

video::ITexture* CMeteor::getFireTexture()
{
	static const char* images[] = { "particlered", "particlewhite", "particlegreen", "particlemagenta", "particlecyan" };

	if (!fireTexture)
	{
		stringc texturePath = stringc("media/particles/") + stringc(images[factory->R.random() % 5]) + stringc(".bmp");
		fireTexture = Engine->Driver->getTexture(texturePath.c_str());
	}
	
	return fireTexture;
}

void CMeteor::addFireEffect()
{
	if (ps)
		return;

	u32 duration = factory->R.random(1000) + 750;

	ps = Engine->Smgr->addParticleSystemSceneNode(false, node);

	scene::IParticleEmitter* em = ps->createBoxEmitter(
		node->getBoundingBox(), // emitter size
		core::vector3df(0.0f,0.0f,0.0f),   // initial direction
		80,100,                             // emit rate
		video::SColor(0,255,255,255),       // darkest color
		video::SColor(0,255,255,255),       // brightest color
		800,2000,0,                         // min and max age, angle
		core::dimension2df(10.f,10.f),         // min size
		core::dimension2df(10.f,10.f));        // max size
	
	ps->setEmitter(em); // this grabs the emitter
	em->drop(); // so we can drop it here without deleting it
	
	scene::IParticleAffector* paf = ps->createFadeOutParticleAffector();
	
	ps->addAffector(paf); // same goes for the affector
	paf->drop();
	
//		ps->setPosition(core::vector3df(-70,60,40));
//		ps->setScale(core::vector3df(2,2,2));
	ps->setMaterialFlag(video::EMF_LIGHTING, false);
	ps->setMaterialFlag(video::EMF_ZWRITE_ENABLE, false);
	ps->setMaterialTexture(0, getFireTexture());
	ps->setMaterialType(video::EMT_TRANSPARENT_VERTEX_ALPHA);

	stateTime = Engine->Timer->getTime() + duration;
}

void CMeteor::addExplodeEffect()
{
	if (final)
		final->remove();
	node->setVisible(false);
	
	finalDuration = factory->R.random(500) + 750;

	final = Engine->Smgr->addParticleSystemSceneNode(false);
	final->setPosition(node->getPosition());
	final->setRotation(node->getRotation());

	scene::IParticleEmitter* em = final->createSphereEmitter(
		core::vector3df(0.0f,0.0f,0.0f), factory->R.random(10) + 10,
		core::vector3df(0.0f,0.02f,0.0f),   // initial direction
		500,500,                             // emit rate
		video::SColor(0,255,255,255),       // darkest color
		video::SColor(0,255,255,255),       // brightest color
		finalDuration,finalDuration,360,                         // min and max age, angle
		core::dimension2df(15.f,15.f),         // min size
		core::dimension2df(20.f,20.f));        // max size
	
	final->setEmitter(em); // this grabs the emitter
	em->drop(); // so we can drop it here without deleting it
	
	scene::IParticleAffector* paf = final->createFadeOutParticleAffector(video::SColor(0,0,0,0), finalDuration);
	
	final->addAffector(paf); // same goes for the affector
	paf->drop();
	
	final->setMaterialFlag(video::EMF_LIGHTING, false);
	final->setMaterialFlag(video::EMF_ZWRITE_ENABLE, false);
	final->setMaterialTexture(0, getFireTexture());
	final->setMaterialType(video::EMT_TRANSPARENT_VERTEX_ALPHA);

	stateTime = Engine->Timer->getTime() + finalDuration;
	
	irrklang::ISound* snd = Engine->Sound->play3D("media/sound/explosion.wav", node->getAbsolutePosition(), false, true);
	if (snd)
	{
		snd->setMinDistance(100.0f);
		snd->setIsPaused(false);
		snd->drop();
	}
}

void CMeteor::enter(SAutomataDelta* s, void* data) 
{
	if (s->delta == ET_COLLISION)
	{
		irrklang::ISound* snd = Engine->Sound->play3D("media/sound/bidon.wav", node->getAbsolutePosition(), false, true);
		if (snd)
		{
			snd->setMinDistance(100.0f);
			snd->setIsPaused(false);
			snd->drop();
		}
		if (((CEntity*) data)->getType() == CGame::EET_METEOR)
			explosionLevel = ((CMeteor*) data)->explosionLevel + 1;
	}
	
	switch (state)
	{
		case ES_FIRED:
			addFireEffect();
			break;
		
		case ES_EXPLODED_BEGIN:
			Game->addScore(10 * explosionLevel);
			addExplodeEffect();
			break;
			
		case ES_EXPLODED_END:
			final->getEmitter()->setMaxParticlesPerSecond(0);
			final->getEmitter()->setMinParticlesPerSecond(0);
			stateTime = Engine->Timer->getTime() + finalDuration;
			break;
			
		case ES_STOP:
			factory->removeMeteor(this);
			break;
			
		default:
			break;
	}
}

void CMeteor::step(u32 t)
{
	if (factory->hilighted == this)
	{
		node->getMaterial(0).DiffuseColor = video::SColor(0, 0, 0, 0);
		node->getMaterial(0).EmissiveColor = video::SColor(255, 0, 255, 0);
	}
	else
	{
		node->getMaterial(0).DiffuseColor = video::SColor(255, 255, 255, 255);
		node->getMaterial(0).EmissiveColor = video::SColor(0, 0, 0, 0);
	}
		
	if (t >= deathTime)
		factory->removeMeteor(this);
		
	if (stateTime < t)
		delta(ET_STATE_TIME, 0);
}

void CMeteor::collision(CEntity* e)
{
	CGame::E_ENTITY_TYPE type = e ? (CGame::E_ENTITY_TYPE) e->getType() : CGame::EET_UNKNOWN;
	
	switch (type)
	{
		case CGame::EET_METEOR:
		{
			CMeteor* m = (CMeteor*) e;
			if (factory->launched == this || m->ps)	// TODO test with m->state once #29 implemented
				delta(ET_COLLISION, e); 
			break;
		}
		
		case CGame::EET_SHUTTLE:
			delta(ET_BIG_THING_COLLISION, e);
			break;
			
		default:			
			break;
	}
}

SAutomataDelta CMeteorFactory::GData[] =
{
	{ CMeteor::ES_START, CMeteor::ET_START, CMeteor::ES_START },
	{ CMeteor::ES_START, CMeteor::ET_COLLISION, CMeteor::ES_FIRED },
	{ CMeteor::ES_START, CMeteor::ET_BIG_THING_COLLISION, CMeteor::ES_EXPLODED_BEGIN },
	
	{ CMeteor::ES_FIRED, CMeteor::ET_STATE_TIME, CMeteor::ES_EXPLODED_BEGIN },
	
	{ CMeteor::ES_EXPLODED_BEGIN, CMeteor::ET_STATE_TIME, CMeteor::ES_EXPLODED_END },	

	{ CMeteor::ES_EXPLODED_END, CMeteor::ET_STATE_TIME, CMeteor::ES_STOP },	

	{ -1, -1, -1 },	
};

CMeteorFactory::CMeteorFactory() : last_t(0)
{
//	mesh = Engine->Smgr->getMesh("media/crates/barrel01.3ds");
	mesh = Engine->Smgr->getMesh("media/crates/barrel.obj");
/*	IMeshManipulator* mm = Engine->Smgr->getMeshManipulator();
	mm->recalculateNormals(mesh);*/
	
	G = new CAutomataGraph(GData);
	selected = hilighted = launched = 0;
	MeteorsSpaceID = dHashSpaceCreate(0);
}

CMeteorFactory::~CMeteorFactory()
{
	for(list<CMeteor*>::Iterator iter = objects.begin(); iter != objects.end(); iter++)
		delete (*iter);
		
	delete G;
}

CMeteor* CMeteorFactory::addMeteor(const vector3df& position)
{
	CMeteor* meteor = new CMeteor(this, position);
	objects.push_back(meteor);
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

void CMeteorFactory::purge()
{
	for(list<CMeteor*>::Iterator iter = objects.begin(); iter != objects.end(); )
	{
		list<CMeteor*>::Iterator remove = iter;
		iter++;
		if ((*remove)->removeFlag)
		{
			(*remove)->node->remove();
			delete *remove;
			objects.erase(remove);
		}
	}
}

