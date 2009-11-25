//
// C++ Implementation: CSpacecraft
//
// Description:
//
//
// Author: Alain Basty <alain.basty@free.fr>, (C) 2009
//
// Copyright: See COPYING file that comes with this distribution
//
//

#include "spacecraft.h"

using namespace irr;
using namespace irr::core;
using namespace d3;

CSpacecraft::CSpacecraft() : dt(10), speed(vector3df(0.0, 0.0, -100.0))
{
	node = Engine->Smgr->addCameraSceneNodeFPS();
	node->setTarget(vector3df(0.0, 0.0, -10000000.0));
}

CSpacecraft::~CSpacecraft()
{
}

void CSpacecraft::step(u32 t)
{
	if (t - last_t > dt)
	{
		last_t = t;
		node->setPosition(node->getPosition() + speed * dt / 1000.0);
		Engine->Sound->setListenerPosition(node->getAbsolutePosition(), node->getTarget(), vector3df(0,0,0), node->getUpVector());
	}
}

