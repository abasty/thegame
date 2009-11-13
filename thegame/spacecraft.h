//
// C++ class: Spacecraft
//
// Description:
//
//
// Author: Alain Basty <alain.basty@free.fr>, (C) 2009
//
// Copyright: See COPYING file that comes with this distribution
//
//
#ifndef SPACECRAFT_H
#define SPACECRAFT_H

#include "irrlicht.h"
#include "CEngine.h"

using namespace irr;
using namespace irr::core;
using namespace irr::scene;

class CSpacecraft
{
public:
	
	u32 last_t;
	u32 dt;
	vector3df speed;
	
	ICameraSceneNode* node;
	
	CSpacecraft() : dt(10), speed(vector3df(0.0, 0.0, -100.0))
	{
		node = Engine->Smgr->addCameraSceneNodeFPS();
		node->setTarget(vector3df(0.0, 0.0, -10000000.0));
	}
	
	~CSpacecraft()
	{
	}
};

#endif // SPACECRAFT_H
