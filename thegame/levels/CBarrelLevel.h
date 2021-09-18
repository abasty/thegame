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
#include "CSpaceship.h"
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
    CSpacecraft *_spacecraft;
    CShuttle *_shuttle;
    CSpaceship *_spaceship;
    video::ITexture *_aim;
    gui::IGUIFont *_scoreFont;
    ITexture *_menu;

public:
    CBarrelLevel();
    virtual ~CBarrelLevel();

    // IEventHandler related methods
    virtual bool handleEvent(const SEvent &event);

    // CLevel related methods
    virtual void step(u32 t);
    virtual void draw();
};

#endif // BARRELLEVEL_H_
