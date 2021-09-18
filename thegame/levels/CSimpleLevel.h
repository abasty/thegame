//
// C++ class: CSimpleLevel
//
// Description:
//
//
// Author: Alain Basty <alain.basty@free.fr>, (C) 2009
//
// Copyright: See COPYING file that comes with this distribution
//
//

#ifndef SIMPLELEVEL_H_
#define SIMPLELEVEL_H_

#include "irrlicht.h"
#include "CEngine.h"
#include "IEventHandler.h"
#include "CLevel.h"

#include "CSpaceship.h"

using namespace irr;
using namespace irr::core;
using namespace irr::scene;
using namespace irr::video;

using namespace d3;

class CSimpleLevel : public CLevel, implements IEventHandler
{
private:
    ICameraSceneNode *camera;
    CSpaceship *spaceship;
    ISceneNode *cube;

    gui::IGUIFont *font;

public:
    CSimpleLevel();
    virtual ~CSimpleLevel();

    // IEventHandler related methods
    virtual bool handleEvent(const SEvent &event);

    // CLevel related methods
    /*
    virtual void step(u32 t);*/
    virtual void draw();
};

#endif // SIMPLELEVEL_H_
