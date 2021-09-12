//
// C++ Implementation: CSimpleLevel
//
// Description:
//
//
// Author: Alain Basty <alain.basty@free.fr>, (C) 2021
//
// Copyright: See COPYING file that comes with this distribution
//
//

#include <irrlicht.h>
#include "CEngine.h"
#include "CLuaContext.h"

#include "CGame.h"
#include "CSimpleLevel.h"

using namespace irr;
using namespace irr::core;
using namespace irr::scene;

using namespace d3;

CSimpleLevel::CSimpleLevel() : CLevel()
{
    Engine->registerForEvents(this);
    Engine->Device->getCursorControl()->setVisible(false);

    markForAddEntity(new CSpaceship(vector3df(-80.0, 0.0, 60.0f)));
    markForAddEntity(new CSpaceship(vector3df(0.0, 0.0, 100.0f)));
    markForAddEntity(new CSpaceship(vector3df(80.0, 0.0f, 60.0f)));

    Engine->Smgr->addCameraSceneNodeFPS();
}

CSimpleLevel::~CSimpleLevel()
{
    Engine->unRegisterForEvents(this);
}

bool CSimpleLevel::handleEvent(const SEvent &event)
{
    // Pause key
    if (event.EventType == EET_KEY_INPUT_EVENT && event.KeyInput.Key == 'P' && event.KeyInput.PressedDown)
    {
        if (Engine->Timer->isStopped())
            Engine->Timer->start();
        else
            Engine->Timer->stop();
        return true;
    }

    return false;
}

void CSimpleLevel::step(u32 t)
{
    // Nothing more to do for now !
    CLevel::step(t);
}

void CSimpleLevel::draw()
{
    CLevel::draw();
}
