//
// C++ class: CSpacecraft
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
	
	CSpacecraft();
	~CSpacecraft();

	void step(u32 t);
};

#endif // SPACECRAFT_H
