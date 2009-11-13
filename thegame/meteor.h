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
	
	CMeteor(const vector3df& position)
	{
		static const char* images[] = { "barrel01", "digrevb1", "jonb1", "jonb2", "Ozb1", "pavorb1", "santuralb1", "Wilkob1" };
		stringc s;
		
		// create the irrlicht node
		node = (ISceneNode*) Engine->mediaLoad("media/crates/barrel01.3ds");
		node->setPosition(position);
		node->setScale(vector3df(0.2, 0.2, 0.2));
		node->setRotation(vector3df(Engine->random(90), Engine->random(90), Engine->random(90)));
		s = stringc("media/crates/") + stringc(images[Engine->random() % 8]) + stringc(".jpg");
		video::ITexture* texture = Engine->Driver->getTexture(s.c_str());
		node->getMaterial(0).setTexture(0, texture);

		// add a mass
		dMass mass;
		const core::vector3df boundingBoxExtent = node->getTransformedBoundingBox().getExtent();
		dMassSetBoxTotal(&mass, (dReal) 100, (dReal) boundingBoxExtent.X, (dReal) boundingBoxExtent.Y, (dReal) boundingBoxExtent.Z);
		addBody(&mass);

		// add angular velocity		
		dBodySetAngularVel(bodyID, Engine->randomf() * PI / 4, Engine->randomf() * PI / 4, Engine->randomf() * PI / 4);  
	}
	
	~CMeteor()
	{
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

#endif
