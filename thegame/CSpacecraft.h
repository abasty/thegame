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
#include "CEntity.h"

using namespace irr;
using namespace irr::core;
using namespace irr::scene;
using namespace d3;

class CSpacecraft :  public CEntity
{
public:
	vector3df speed;
	
	ICameraSceneNode* camera;
	
	CSpacecraft();
	~CSpacecraft();

	virtual void step(u32 t);
};

#endif // SPACECRAFT_H
