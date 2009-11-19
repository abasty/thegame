//
// C++ class: Meteor
//
// Description:
//
//
// Author: Alain Basty <alain.basty@free.fr>, (C) 2009
//
// Copyright: See COPYING file that comes with this distribution
//
//
#ifndef METEOR_H
#define METEOR_H

#include "irrlicht.h"
#include "ode/ode.h"
#include "CEngine.h"
#include "CEntity.h"
#include "CAutomata.h"
#include "CRandomGenerator.h"

using namespace irr;
using namespace irr::core;
using namespace irr::scene;

using namespace d3;

class CMeteor : public CEntity, public CAutomata
{
public:

	enum E_TRANSITION {
		ET_START,
		ET_COLLISION,
		ET_TIME
	};
	
	enum E_STATE {
		ES_START,
		ES_FIRED,
		ES_EXPLODED_BEGIN,
		ES_EXPLODED_END
	};
	
	static SDelta G[];
	
	static IAnimatedMesh* mesh;
	static CRandomGenerator R;
	u32 finalDuration;
	vector3df v;
	video::ITexture* texture;
	video::ITexture* fireTexture;
	IParticleSystemSceneNode* ps;
	IParticleSystemSceneNode* final;
	u32 stateTime;
	u32 state;
	
	CMeteor(const vector3df& position) : CAutomata(G)
	{
		static const char* images[] = { "barrel01", "digrevb1", "jonb1", "jonb2", "Ozb1", "pavorb1", "santuralb1", "Wilkob1" };
		stringc texturePath;
		dMass mass;
		
		if (!mesh)
		{
			matrix4 m;
			mesh = Engine->Smgr->getMesh("media/crates/barrel01.3ds");
			aabbox3df bbox = mesh->getBoundingBox();
			vector3df v = (bbox.MaxEdge + bbox.MinEdge) / 2;
			m.setTranslation(-v);
			Engine->Smgr->getMeshManipulator()->transform(mesh, m);
		}
			
//		node = Engine->Smgr->addCubeSceneNode(30);
		node = Engine->Smgr->addAnimatedMeshSceneNode(mesh); //Engine->Smgr->getMesh("media/crates/barrel01.3ds"));
		node->setPosition(position);
		node->setScale(vector3df(0.2, 0.2, 0.2));
		
	 	node->setMaterialFlag(video::EMF_LIGHTING, false);
		texturePath = stringc("media/crates/") + stringc(images[R.random() % 8]) + stringc(".jpg");
		texture = Engine->Driver->getTexture(texturePath.c_str());
		node->getMaterial(0).setTexture(0, texture);
		node->getMaterial(0).EmissiveColor = video::SColor(255, 0, 255, 0);
		
		//node->setDebugDataVisible(EDS_BBOX);
		
		// add a body and geom
		node->updateAbsolutePosition();
		const core::vector3df boundingBoxExtent = node->getTransformedBoundingBox().getExtent();
		geomID = dCreateBox(Engine->Level->PhysicsSpaceID, (dReal) boundingBoxExtent.X, (dReal) boundingBoxExtent.Y, (dReal) boundingBoxExtent.Z);
		dMassSetBoxTotal(&mass, (dReal) 10, (dReal) boundingBoxExtent.X, (dReal) boundingBoxExtent.Y, (dReal) boundingBoxExtent.Z);
		addBody(&mass);

		// add angular velocity		
		dBodySetAngularVel(bodyID, R.randomf() * PI / 4, R.randomf() * PI / 4, R.randomf() * PI / 4);
		
		final = ps = 0;
		stateTime = -1;
		state = 0;
	}
	
	~CMeteor()
	{
		if (final)
			final->remove();
	}
	
	void addFireEffect()
	{
		u32 duration = R.random(1000) + 750;

		if (ps)
			return;

		static const char* images[] = { "particlered", "particlewhite", "particlegreen", "particlemagenta", "particlecyan" };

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
		stringc texturePath = stringc("media/particles/") + stringc(images[R.random() % 5]) + stringc(".bmp");
		fireTexture = Engine->Driver->getTexture(texturePath.c_str());
		ps->setMaterialTexture(0, Engine->Driver->getTexture(texturePath));
		ps->setMaterialType(video::EMT_TRANSPARENT_VERTEX_ALPHA);
		
		state = 1;
		stateTime = Engine->Timer->getTime() + duration;
	}
	
	void addExplodeEffect()
	{
		if (final)
			final->remove();
		node->setVisible(false);
		
		finalDuration = R.random(500) + 750;

		final = Engine->Smgr->addParticleSystemSceneNode(false);
		final->setPosition(node->getPosition());
		final->setRotation(node->getRotation());

		scene::IParticleEmitter* em = final->createSphereEmitter(
			core::vector3df(0.0f,0.0f,0.0f),  R.random(10) + 10,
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
		final->setMaterialTexture(0, fireTexture);
		final->setMaterialType(video::EMT_TRANSPARENT_VERTEX_ALPHA);

		state = 2;
		stateTime = Engine->Timer->getTime() + finalDuration;
	}

	
	// this should move to an automata and explode to 
	// step(t)
	// meteor->transition(CMeteor::<transition>)
	bool exploded(u32 t)
	{
		// time not elapsed
		if (stateTime > t)
			return false;
			
		// time elapsed
		if (state == 1)
		{
			addExplodeEffect();
			return false;
		}
			
		if (state == 2)
		{
			final->getEmitter()->setMaxParticlesPerSecond(0);
			final->getEmitter()->setMinParticlesPerSecond(0);
			state = 3;
			stateTime = Engine->Timer->getTime() + finalDuration;
			return false;
		}
		
		if (state == 3)
		{
			state = 4;
			return true;
		}
			
		return false;
	}
	
};

class CMeteorList
{
public:	
	u32 last_t;
	list<CMeteor*> objects;
	CMeteorList() : last_t(0)
	{
	}
	
	~CMeteorList()
	{
		for(list<CMeteor*>::Iterator iter = objects.begin(); iter != objects.end(); iter++)
			delete (*iter);
	}
};


IAnimatedMesh* CMeteor::mesh = 0;
CRandomGenerator CMeteor::R;

CAutomata::SDelta CMeteor::G[] =
{
	{ CMeteor::ES_START, CMeteor::ET_START, CMeteor::ES_START },
	{ CMeteor::ES_START, CMeteor::ET_COLLISION, CMeteor::ES_FIRED },
	
	{ CMeteor::ES_FIRED, CMeteor::ET_TIME, CMeteor::ES_EXPLODED_BEGIN },
	
	{ CMeteor::ES_EXPLODED_BEGIN, CMeteor::ET_TIME, CMeteor::ES_EXPLODED_END },	

	{ -1, -1, -1 },	
};


#endif
