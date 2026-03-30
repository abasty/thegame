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

    _back = Engine->driver->getTexture("media/images/M42.jpeg");

    gui::IGUIEnvironment *guiEnv = Engine->gui;
    core::dimension2d<u32> sz = Engine->driver->getScreenSize();
    const s32 cx = (s32)sz.Width  / 2;
    const s32 bw = 340, bh = 56, gap = 18;
    const s32 totalH = 3 * bh + 2 * gap;
    const s32 by = (s32)sz.Height * 55 / 100 - totalH / 2;

    // Title text
    gui::IGUIStaticText *title = guiEnv->addStaticText(
        L"The Game",
        core::rect<s32>(cx - 300, (s32)sz.Height / 4, cx + 300, (s32)sz.Height / 4 + 70),
        false, false, 0, -1, false);
    title->setTextAlignment(gui::EGUIA_CENTER, gui::EGUIA_CENTER);
    title->setOverrideColor(video::SColor(255, 255, 220, 50));

    // Menu buttons
    guiEnv->addButton(
        core::rect<s32>(cx - bw/2, by, cx + bw/2, by + bh),
        0, EBI_PLAY_BARREL, L"Play - Barrel mode", L"Start a Barrel level");
    guiEnv->addButton(
        core::rect<s32>(cx - bw/2, by + bh + gap, cx + bw/2, by + 2*bh + gap),
        0, EBI_PLAY_SIMPLE, L"Play - Simple mode", L"Start a Simple level");
    guiEnv->addButton(
        core::rect<s32>(cx - bw/2, by + 2*(bh + gap), cx + bw/2, by + 2*(bh + gap) + bh),
        0, EBI_QUIT, L"Quit", L"Exit the game");
}

CIntroLevel::~CIntroLevel()
{
    Engine->unRegisterForEvents(this);
}

bool CIntroLevel::handleEvent(const SEvent &event)
{
    // Keyboard shortcuts (P / S)
    if (event.EventType == EET_USER_EVENT)
    {
        stringc action = Engine->getActionName(event);
        if (action == "") return false;
        if (action == "menu-start-barrel")
        {
            Engine->exitLoop(CGame::ES_BARREL);
            return true;
        }
        if (action == "menu-start-simple")
        {
            Engine->exitLoop(CGame::ES_SIMPLE);
            return true;
        }
    }

    // GUI button clicks
    if (event.EventType == EET_GUI_EVENT &&
        event.GUIEvent.EventType == gui::EGET_BUTTON_CLICKED)
    {
        switch (event.GUIEvent.Caller->getID())
        {
        case EBI_PLAY_BARREL:
            Engine->exitLoop(CGame::ES_BARREL);
            return true;
        case EBI_PLAY_SIMPLE:
            Engine->exitLoop(CGame::ES_SIMPLE);
            return true;
        case EBI_QUIT:
            Engine->exitLoop(CGame::ES_STOP);
            return true;
        }
    }

    return false;
}

void CIntroLevel::draw()
{
    CLevel::draw();
    core::dimension2d<u32> screenSize = Engine->driver->getScreenSize();

    // Background image
    Engine->driver->draw2DImage(
        _back,
        rect<s32>(0, 0, screenSize.Width, screenSize.Height),
        rect<s32>(0, 0, _back->getOriginalSize().Width, _back->getOriginalSize().Height),
        0, 0, true);

    // GUI (buttons, title text, etc.)
    Engine->gui->drawAll();
}
