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

#include <assert.h>
#include "irrlicht.h"
#include "ode/ode.h"
#include "CEngine.h"
#include "CEntity.h"

using namespace irr;
using namespace irr::core;
using namespace irr::scene;

using namespace d3;

class CMeteor : public CEntity
{
public:

	static IAnimatedMesh* mesh; 
	vector3df v;
	video::ITexture* texture;
	IParticleSystemSceneNode* ps;

	CMeteor(const vector3df& position)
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
		texturePath = stringc("media/crates/") + stringc(images[Engine->random() % 8]) + stringc(".jpg");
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
		dBodySetAngularVel(bodyID, Engine->randomf() * PI / 4, Engine->randomf() * PI / 4, Engine->randomf() * PI / 4);
		
		ps = 0;
	}
	
	~CMeteor()
	{
	}
	
	void addEffect()
	{
		if (!ps)
		{
			static const char* images[] = { "particlered", "particlewhite", "portal4", "smoke", "fireball" };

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
			stringc texturePath = stringc("media/particles/") + stringc(images[Engine->random() % 5]) + stringc(".bmp");
			texture = Engine->Driver->getTexture(texturePath.c_str());
			ps->setMaterialTexture(0, Engine->Driver->getTexture(texturePath));
			ps->setMaterialType(video::EMT_TRANSPARENT_VERTEX_ALPHA);
		}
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

#endif
