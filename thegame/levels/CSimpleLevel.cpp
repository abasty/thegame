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

CSimpleLevel::CSimpleLevel() : CLevel()
{
    Engine->registerForEvents(this);
    Engine->loadControlsSection("level");
    Engine->device->getCursorControl()->setVisible(false);

    font = Engine->gui->getFont("media/fonts/lcd28.xml");

    // markForAddEntity(new CSpaceship(vector3df(-80.0, 0.0, 60.0f)));
    // markForAddEntity(new CSpaceship(vector3df(80.0, 0.0f, 60.0f)));

    // Magic rotate the starchip mesh, once and only once when the level is
    // loaded/created.
    CSpaceship::meshReset();

    vector3df init = vector3df(0, 0, 0);
    markForAddEntity(spaceship = new CSpaceship(init, vector3df(-50, -100, 10), 10.0));

    // cube = Engine->scene->addCubeSceneNode(30);
    // cube->setDebugDataVisible(EDS_MESH_WIRE_OVERLAY | EDS_NORMALS);

    camera = Engine->scene->addCameraSceneNodeFPS();
    camera->setPosition(vector3df(0.0, 50.0, 0.0));
    camera->setTarget(init);
    camera->setUpVector(vector3df(0, 0, 1));
}

CSimpleLevel::~CSimpleLevel()
{
    Engine->unRegisterForEvents(this);
}

bool CSimpleLevel::handleEvent(const SEvent &event)
{
    if (event.EventType == EET_USER_EVENT)
    {
        stringc action = Engine->getActionName(event);
        if (action == "pause-toggle")
        {
            if (Engine->timer->isStopped())
                Engine->timer->start();
            else
                Engine->timer->stop();
            return true;
        }
    }

    return false;
}

/*
void CSimpleLevel::step(u32 t)
{
    // Nothing more to do for now !
    CLevel::step(t);
}
*/

// The ::draw() method allows levels to add info on screen. In this example, the
// position ofthe spaceship
void CSimpleLevel::draw()
{
    CLevel::draw();
    if (font)
    {
        vector3df ship = spaceship->node->getPosition();
        stringc tmp = stringc("ship pos: ") + stringc(int(ship.X)) + ", " + stringc(int(ship.Y)) + ", " + stringc(int(ship.Z));
        font->draw(tmp.c_str(), core::rect<s32>(0, 0, 300, 50), video::SColor(255, 0, 0, 0));
    }
}
