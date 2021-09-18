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
    switch (event.EventType)
    {
    case EET_KEY_INPUT_EVENT:
        // Pressing ESC in the game has different behavior but stops the current level.
        // As it is declared here, it overrides level events.
        if (event.KeyInput.Key == 27 && event.KeyInput.PressedDown)
        {
            exitLoop(ES_STOP);
            return true;
        }
        break;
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

    while (state != ES_STOP)
    {
        switch (state)
        {
        case ES_INTRO:
            runLevel(new CIntroLevel());
            break;
        case ES_BARREL:
            runLevel(new CBarrelLevel());
            break;
        }
        next = runLoop();
        exitCurrentLevel();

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
