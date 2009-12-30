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

class CSpacecraft :  public CEntity, public IEventSensible
{
private:
	gui::ICursorControl *CursorControl;

public:
	position2d<f32> CenterCursor, CursorPos;

	f32 speed;
	
	ICameraSceneNode* camera;
	ILightSceneNode* light;
	ISceneNode* ship;
	ISceneNode* laser;
	
	bool cameraInMode;
	
	CSpacecraft();
	~CSpacecraft();

	virtual bool event(const SEvent& event);

	virtual void step(u32 t);
	virtual void collision(CEntity* e);	
	virtual u32 getType() { return CGame::EET_SPACECRAFT; };
	
	void updateCamera();
};

#endif // SPACECRAFT_H
