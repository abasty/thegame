/*
 * CIntroLevel.cpp
 *
 *  Created on: 7 nov. 2010
 *      Author: alain
 */

#include "irrlicht.h"
#include "CIntroLevel.h"
#include "CEngine.h"
#include "CGame.h"

CIntroLevel::CIntroLevel()
{
    Engine->registerForEvents(this);
    Engine->loadControlsSection("intro");

    _menu = Engine->driver->getTexture("media/menu/menu.png");
    _back = Engine->driver->getTexture("media/images/M42.jpeg");
}

CIntroLevel::~CIntroLevel()
{
    Engine->unRegisterForEvents(this);
}

bool CIntroLevel::handleEvent(const SEvent &event)
{
    if (event.EventType == EET_USER_EVENT)
    {
        stringc action = Engine->getActionName(event);
        if (action == "") return false;
        // P: lancer le mode Barrel
        if (action == "menu-start-barrel")
        {
            Engine->exitLoop(CGame::ES_BARREL);
            return true;
        }
        // S: lancer le mode Simple
        if (action == "menu-start-simple")
        {
            Engine->exitLoop(CGame::ES_SIMPLE);
            return true;
        }
    }

    return false;
}

void CIntroLevel::draw()
{
    CLevel::draw();
    core::dimension2d<u32> screenSize = Engine->driver->getScreenSize();
    Engine->driver->draw2DImage(
        _back,
        rect<s32>(0, 0, screenSize.Width, screenSize.Height),
        rect<s32>(0, 0, _back->getOriginalSize().Width, _back->getOriginalSize().Height),
        0, 0, true);
    Engine->driver->draw2DImage(
        _menu,
        rect<s32>(0, 0, screenSize.Width, screenSize.Height),
        rect<s32>(0, 0, _menu->getOriginalSize().Width, _menu->getOriginalSize().Height),
        0, 0, true);
}
