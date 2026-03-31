//
// C++ Implementation: CBarrelLevel
//
// Description:
//
//
// Author: Alain Basty <alain.basty@free.fr>, (C) 2009
//
// Copyright: See COPYING file that comes with this distribution
//
//

#include <irrlicht.h>
#include "CEngine.h"
#include "COrientedBillboardSceneNode.h"
#include "CLuaContext.h"

#include "CGame.h"
#include "CBarrelLevel.h"
#include "CMeteor.h"

using namespace irr;
using namespace irr::core;
using namespace irr::scene;

CBarrelLevel::CBarrelLevel() : CLevel()
{
    CLuaContext config("scripts/CBarrelLevel");

    Engine->registerForEvents(this);
    Engine->loadControlsSection("level");

    Engine->device->getCursorControl()->setVisible(false);

    // FIXME First texture sometimes fails to load correctly
    _aim = Engine->driver->getTexture("media/particles/aim.bmp");
    Engine->driver->makeColorKeyTexture(_aim, core::position2d<s32>(0, 0));

    _pauseFont = nullptr;
    _lastPauseSize = core::dimension2d<u32>(0, 0);

    odeWorldID = dWorldCreate();
    odeSpaceID = dHashSpaceCreate(0);
    odeContactGroupID = dJointGroupCreate(0);

    if (config.getAsBoolean("sky.dome"))
    {
        SkyBox = Engine->scene->addSkyDomeSceneNode(
            Engine->driver->getTexture(config.getAsString("sky.texture")),
            config.getAsInteger("sky.horiRes"),
            config.getAsInteger("sky.vertRes"),
            1.0);
    }
    else
    {
        SkyBox = Engine->scene->addSkyBoxSceneNode(
            Engine->driver->getTexture("media/skybox/sky.jpg"),
            Engine->driver->getTexture("media/skybox/sky.jpg"),
            Engine->driver->getTexture("media/skybox/sky.jpg"),
            Engine->driver->getTexture("media/skybox/sky_front.jpg"),
            Engine->driver->getTexture("media/skybox/sky.jpg"),
            Engine->driver->getTexture("media/skybox/sky.jpg"),
            0, 0);
    }

    Engine->scene->setAmbientLight(video::SColorf(1, 1, 1));
    ILightSceneNode *lightNode = Engine->scene->addLightSceneNode(0, vector3df(0, 0, 0), video::SColorf(1, 1, 1), 10000, 0);
    lightNode->setLightType(video::ELT_DIRECTIONAL);
    lightNode->setRotation(vector3df(0, 120, 0));

    //	lightNode->getLightData().Attenuation = vector3df(1.0f, 1.0f / 10000, 1.0f / (10000 * 10000));

    CMeteor::shared = new CMeteorShared();
    markForAddEntity(_spacecraft = new CSpacecraft());
    markForAddEntity(_shuttle = new CShuttle());

    // Magic rotate the starchip mesh, once and only once when the level is
    // loaded/created.
    CSpaceship::meshReset();

    markForAddEntity(new CSpaceship(vector3df(-80.0, -200.0f, -120.0f), vector3df(0, 0, -1000.0), 50.0));
    markForAddEntity(new CSpaceship(vector3df(0.0, -200.0f, -300.0f), vector3df(0, 0, -10000.0), 50.0));
    markForAddEntity(new CSpaceship(vector3df(80.0, -200.0f, -250.0f), vector3df(0, 0, -300.0), 50.0));

    irrklang::ISound *snd = Engine->sound->play2D("media/sound/electroscape1.ogg", true, false, true);
    if (snd)
    {
        snd->setVolume(0.1);
        snd->drop();
    }

    _scoreFont = Engine->gui->getFont("media/fonts/lcd28.xml");
}

void CBarrelLevel::_buildPauseMenu()
{
    gui::IGUIEnvironment *guiEnv = Engine->gui;
    guiEnv->clear();

    core::rect<s32> vp = Engine->getViewport();
    _lastPauseSize = Engine->driver->getScreenSize();

    if (!_pauseFont)
    {
        _pauseFont = guiEnv->getFont("media/fonts/lcd48.xml");
        if (!_pauseFont)
            _pauseFont = guiEnv->getBuiltInFont();
    }

    const s32 cx  = (vp.UpperLeftCorner.X + vp.LowerRightCorner.X) / 2;
    const s32 vpY = vp.UpperLeftCorner.Y;
    const s32 vpH = (s32)vp.getHeight();
    const s32 bw = 480, bh = 72, gap = 24;
    const s32 totalH = 2 * bh + gap;
    const s32 by = vpY + vpH / 2 - totalH / 2;

    // Title
    gui::IGUIStaticText *title = guiEnv->addStaticText(
        L"PAUSE",
        core::rect<s32>(cx - 300, by - 100, cx + 300, by - 20),
        false, false, 0, -1, false);
    title->setTextAlignment(gui::EGUIA_CENTER, gui::EGUIA_CENTER);
    title->setOverrideColor(video::SColor(255, 255, 220, 50));
    title->setOverrideFont(_pauseFont);

    // Shared rects (relative to button)
    const core::rect<s32> labelRect(12,      0, bw - 159, bh);
    const core::rect<s32> scRect   (bw - 155, 0, bw -   8, bh);
    const video::SColor labelColor(255, 255, 255, 255);
    const video::SColor scColor   (255, 255, 220,  50);
    const s32 x0 = cx - bw/2, x1 = cx + bw/2;

    auto addBtn = [&](s32 y, int id, const wchar_t *label, const wchar_t *shortcut)
    {
        gui::IGUIButton *btn = guiEnv->addButton(
            core::rect<s32>(x0, y, x1, y + bh), 0, id, L"", L"");

        gui::IGUIStaticText *lbl = guiEnv->addStaticText(label, labelRect, false, false, btn, -1, false);
        lbl->setTextAlignment(gui::EGUIA_UPPERLEFT, gui::EGUIA_CENTER);
        lbl->setOverrideColor(labelColor);
        lbl->setOverrideFont(_pauseFont);

        gui::IGUIStaticText *sc = guiEnv->addStaticText(shortcut, scRect, false, false, btn, -1, false);
        sc->setTextAlignment(gui::EGUIA_LOWERRIGHT, gui::EGUIA_CENTER);
        sc->setOverrideColor(scColor);
        sc->setOverrideFont(_pauseFont);
    };

    addBtn(by,            EBI_RESUME,    L"Resume",    L"[P]");
    addBtn(by + bh + gap, EBI_MAIN_MENU, L"Main Menu", L"[Esc]");
}

CBarrelLevel::~CBarrelLevel()
{
    Engine->unRegisterForEvents(this);

    delete CMeteor::shared;
    CMeteor::shared = 0;

    // If the game has been paused in this level
    if (Engine->timer->isStopped())
        Engine->timer->start();
}

bool CBarrelLevel::handleEvent(const SEvent &event)
{
    if (event.EventType == EET_USER_EVENT)
    {
        stringc action = Engine->getActionName(event);
        if (action == "pause-toggle")
        {
            if (Engine->timer->isStopped())
            {
                // Resume
                Engine->timer->start();
                Engine->gui->clear();
                Engine->device->getCursorControl()->setVisible(false);
            }
            else
            {
                // Pause
                Engine->timer->stop();
                Engine->device->getCursorControl()->setVisible(true);
                _buildPauseMenu();
            }
            return true;
        }
    }

    // GUI button clicks (pause menu)
    if (event.EventType == EET_GUI_EVENT &&
        event.GUIEvent.EventType == gui::EGET_BUTTON_CLICKED)
    {
        switch (event.GUIEvent.Caller->getID())
        {
        case EBI_RESUME:
            Engine->timer->start();
            Engine->gui->clear();
            Engine->device->getCursorControl()->setVisible(false);
            return true;
        case EBI_MAIN_MENU:
            Engine->exitLoop(CGame::ES_STOP);
            return true;
        }
    }

    return false;
}

void CBarrelLevel::step(u32 t)
{
    // Nothing more to do for now !
    CLevel::step(t);
}

void CBarrelLevel::draw()
{
    core::dimension2d<u32> screenSize = Engine->driver->getScreenSize();

    CLevel::draw();
    // After CLevel::draw(), viewport is restored to full-screen.
    // Compute viewport-relative coordinates for HUD elements.
    core::rect<s32> vp = Engine->getViewport();
    const s32 vpCX = (vp.UpperLeftCorner.X + vp.LowerRightCorner.X) / 2;
    const s32 vpCY = (vp.UpperLeftCorner.Y + vp.LowerRightCorner.Y) / 2;
    const s32 vpW  = (s32)vp.getWidth();
    const s32 vpH  = (s32)vp.getHeight();
    const s32 vpX0 = vp.UpperLeftCorner.X;
    const s32 vpY0 = vp.UpperLeftCorner.Y;

    if (Engine->timer->isStopped())
    {
        if (screenSize != _lastPauseSize)
            _buildPauseMenu();
        Engine->gui->drawAll();
    }

    Engine->driver->draw2DImage(_aim, position2d<s32>(vpCX - 16, vpCY - 16), rect<s32>(0, 0, 31, 31), 0, video::SColor(100, 255, 255, 255), true);

    wchar_t scoreStr[64];
    swprintf(scoreStr, 64, L"SCORE: %07u", Game->Score);
    core::dimension2d<u32> scoreSize = _scoreFont->getDimension(scoreStr);
    _scoreFont->draw(scoreStr, core::rect<s32>(vpX0 + vpW - (s32)scoreSize.Width, vpY0, 0, 0), video::SColor(200, 255, 255, 255));

    swprintf(scoreStr, 64, L"RECORD: %07u", Game->Record);
    scoreSize = _scoreFont->getDimension(scoreStr);
    _scoreFont->draw(scoreStr, core::rect<s32>(vpX0 + vpW - (s32)scoreSize.Width, vpY0 + (s32)scoreSize.Height, 0, 0), video::SColor(200, 255, 255, 255));

    swprintf(scoreStr, 64, L"SPEED: %04u", (u32)_spacecraft->velocity);
    _scoreFont->draw(scoreStr, core::rect<s32>(vpX0, vpY0, 0, 0), video::SColor(200, 255, 255, 255));

    swprintf(scoreStr, 64, L"HP: %04u", (u32)_spacecraft->healthPoints);
    _scoreFont->draw(scoreStr, core::rect<s32>(vpX0, vpY0 + (s32)scoreSize.Height, 0, 0), video::SColor(200, 255, 255, 255));

// Display debug spacecraft axis
#if 0
    matrix4 m;
    m.setRotationDegrees(_spacecraft->node->getRotation()); // get the rotation matrix of the node
    vector3df position = _spacecraft->node->getPosition();

    vector3df toZ = vector3df(0, 0, 1); // look forward node relative
    vector3df toY = vector3df(0, 1, 0); // look forward node relative
    vector3df toX = vector3df(1, 0, 0); // look forward node relative
    m.transformVect(toZ);				// look forward after applying the node rotation matrix
    toZ = toZ.normalize();
    m.transformVect(toY);
    toY = toY.normalize();
    m.transformVect(toX);
    toX = toX.normalize();

    video::SMaterial mat;
    mat.Lighting = false;
    Engine->driver->setMaterial(mat);
    Engine->driver->setTransform(video::ETS_WORLD, core::matrix4());

    Engine->driver->draw3DLine(position, position + toZ * 100, video::SColor(255, 0, 0, 255));
    Engine->driver->draw3DLine(position, position + toY * 10, video::SColor(255, 0, 255, 0));
    Engine->driver->draw3DLine(position, position + toX * 10, video::SColor(255, 255, 0, 0));
#endif

    if (!Engine->timer->isStopped())
    {
        video::SColor moveHudColor(0xff7a69b8);
        Engine->driver->draw2DPolygon(position2di(vpX0 + (s32)(_spacecraft->mousePosition.X * vpW), vpY0 + (s32)(_spacecraft->mousePosition.Y * vpH)), 6, moveHudColor, 6);
        Engine->driver->draw2DLine(position2di(vpCX, vpCY), position2di(vpX0 + (s32)(_spacecraft->mousePosition.X * vpW), vpY0 + (s32)(_spacecraft->mousePosition.Y * vpH)), moveHudColor);
    }
}
