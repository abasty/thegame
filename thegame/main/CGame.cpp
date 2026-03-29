//
// C++ Implementation: D3
//
// Description:
//
//
// Author: Alain Basty <alain.basty@free.fr>, (C) 2008
//
// Copyright: See COPYING file that comes with this distribution
//
//

#include <getopt.h>
#include "CEngine.h"

#include "CGame.h"
#include "CSimpleLevel.h"
#include "CBarrelLevel.h"
#include "CIntroLevel.h"

CGame *Game = NULL;

CGame::CGame(int argc, char *argv[]) : CEngine::CEngine(argc, argv), Score(0), Record(5000)
{
    driver->setTextureCreationFlag(ETCF_ALWAYS_16_BIT, true);
    //	driver->setTextureCreationFlag(ETCF_CREATE_MIP_MAPS, false);
    device->setWindowCaption(L"The Game");
    registerForEvents(this);
}

CGame::~CGame()
{
    unRegisterForEvents(this);
}

bool CGame::handleEvent(const SEvent &event)
{
    if (event.EventType == EET_USER_EVENT)
    {
        const c8 *action = Engine->getActionName(event);
        if (action && strcmp(action, "game-quit") == 0)
        {
            exitLoop(ES_STOP);
            return true;
        }
    }

    return false;
}

void CGame::addScore(u32 points)
{
    Score += points;
    if (Score > Record)
        Record = Score;
}

void CGame::run(const E_STATE s)
{
    state = s;
    s32 next = ES_STOP;

    while (state != ES_STOP && state != ES_ERROR)
    {
        switch (state)
        {
        case ES_INTRO:
            enterLevel(new CIntroLevel());
            break;
        case ES_BARREL:
            enterLevel(new CBarrelLevel());
            break;
        case ES_SIMPLE:
            enterLevel(new CSimpleLevel());
            break;
        }

        next = enterLoop();
        exitLevel();

        if (next == -1)
        {
            state = ES_ERROR;
            continue;
        }

        if (next == ES_STOP && state != ES_INTRO)
            next = ES_INTRO;

        state = next;
    }
}

int main(int argc, char **argv)
{
    Engine = Game = new CGame(argc, argv);
    Game->run(CGame::ES_INTRO);
    delete Game;

    return EXIT_SUCCESS;
}
