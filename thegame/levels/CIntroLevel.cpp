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
    _menuFont = nullptr;
    _lastScreenSize = core::dimension2d<u32>(0, 0);

    _buildMenu();
}


void CIntroLevel::_buildMenu()
{
    gui::IGUIEnvironment *guiEnv = Engine->gui;
    guiEnv->clear();

    core::rect<s32> vp = Engine->getViewport();
    _lastScreenSize = Engine->driver->getScreenSize();
    const s32 cx  = (vp.UpperLeftCorner.X + vp.LowerRightCorner.X) / 2;
    const s32 vpY = vp.UpperLeftCorner.Y;
    const s32 vpH = (s32)vp.getHeight();

    const s32 bw = 480, bh = 72, gap = 24;
    const s32 totalH = 4 * bh + 3 * gap;
    const s32 by = vpY + vpH * 58 / 100 - totalH / 2;

    // Font (cached by Irrlicht, survives gui->clear())
    if (!_menuFont)
    {
        _menuFont = guiEnv->getFont("media/fonts/lcd48.xml");
        if (!_menuFont)
            _menuFont = guiEnv->getBuiltInFont();
    }

    // Title
    gui::IGUIStaticText *title = guiEnv->addStaticText(
        L"The Game",
        core::rect<s32>(cx - 400, vpY + vpH / 5, cx + 400, vpY + vpH / 5 + 90),
        false, false, 0, -1, false);
    title->setTextAlignment(gui::EGUIA_CENTER, gui::EGUIA_CENTER);
    title->setOverrideColor(video::SColor(255, 255, 220, 50));
    title->setOverrideFont(_menuFont);

    // Rects relative to each button's top-left corner (0,0)-(bw,bh)
    const core::rect<s32> labelRect(12,      0, bw - 159, bh);
    const core::rect<s32> scRect   (bw - 155, 0, bw -   8, bh);
    const video::SColor labelColor(255, 255, 255, 255);
    const video::SColor scColor   (255, 255, 220,  50);
    const s32 x0 = cx - bw/2, x1 = cx + bw/2;

    auto addMenuButton = [&](s32 y, int id, const wchar_t *label, const wchar_t *shortcut)
    {
        gui::IGUIButton *btn = guiEnv->addButton(
            core::rect<s32>(x0, y, x1, y + bh), 0, id, L"", L"");

        gui::IGUIStaticText *lbl = guiEnv->addStaticText(label, labelRect, false, false, btn, -1, false);
        lbl->setTextAlignment(gui::EGUIA_UPPERLEFT, gui::EGUIA_CENTER);
        lbl->setOverrideColor(labelColor);
        lbl->setOverrideFont(_menuFont);

        gui::IGUIStaticText *sc = guiEnv->addStaticText(shortcut, scRect, false, false, btn, -1, false);
        sc->setTextAlignment(gui::EGUIA_LOWERRIGHT, gui::EGUIA_CENTER);
        sc->setOverrideColor(scColor);
        sc->setOverrideFont(_menuFont);
    };

    addMenuButton(by,                  EBI_PLAY_BARREL, L"Play",                                        L"[P]");
    addMenuButton(by + bh + gap,       EBI_PLAY_SIMPLE, L"Test",                                        L"[S]");
    addMenuButton(by + 2 * (bh + gap), EBI_FULLSCREEN,
        Engine->isFullscreen() ? L"Windowed" : L"Fullscreen",                                           L"[F]");
    addMenuButton(by + 3 * (bh + gap), EBI_QUIT,        L"Quit",                                        L"[Esc]");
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
        case EBI_FULLSCREEN:
            Engine->toggleFullscreen(); // restarts the process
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

    // Rebuild GUI if the window was resized
    if (screenSize != _lastScreenSize)
        _buildMenu();

    // Background image: clipped to the 16:9 viewport rect (bars remain black)
    core::rect<s32> vp = Engine->getViewport();
    Engine->driver->draw2DImage(
        _back,
        vp,
        rect<s32>(0, 0, _back->getOriginalSize().Width, _back->getOriginalSize().Height),
        0, 0, true);

    // GUI (buttons, title text, etc.)
    Engine->gui->drawAll();
}
