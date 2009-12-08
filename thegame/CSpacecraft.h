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

#include "CGame.h"

using namespace irr;
using namespace irr::core;
using namespace irr::scene;
using namespace d3;

class CSpacecraft :  public CEntity
{
public:
	vector3df speed;
	
	ICameraSceneNode* camera;
	ILightSceneNode* light;
	
	CSpacecraft();
	~CSpacecraft();

	virtual void step(u32 t);
	virtual void collision(CEntity* e);	
	virtual u32 getType() { return CGame::EET_SPACECRAFT; };
};

#endif // SPACECRAFT_H
