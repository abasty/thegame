//
// C++ class: CBarrelLevel
//
// Description:
//
//
// Author: Alain Basty <alain.basty@free.fr>, (C) 2009
//
// Copyright: See COPYING file that comes with this distribution
//
//

#ifndef BARRELLEVEL_H_
#define BARRELLEVEL_H_

#include "irrlicht.h"
#include "CEngine.h"
#include "IEventHandler.h"
#include "CLevel.h"

#include "CMeteor.h"
#include "CSpacecraft.h"
#include "CShuttle.h"
#include "CLaser.h"

using namespace irr;
using namespace irr::core;
using namespace irr::scene;
using namespace irr::video;

using namespace d3;

class CBarrelLevel : public CLevel, implements IEventHandler
{
private:
	CSpacecraft* spacecraft;
	CShuttle* shuttle;
	video::ITexture* aim;
	dJointGroupID PhysicsContactGroupID;
	CRandomGenerator R;
	gui::IGUIFont* ScoreFont;
	u32 weapon2_last_t;
	bool weapon2;
	ITexture* menu;

public:
	CMeteorFactory* meteors;

	CBarrelLevel();
	virtual ~CBarrelLevel();
	virtual bool handleEvent(const SEvent& event);
	static const int MaxContacts = 1;
	virtual void nearCallback(void *data, dGeomID o1, dGeomID o2);
	virtual void step(u32 t);
	virtual void draw();
};

#endif // BARRELLEVEL_H_

