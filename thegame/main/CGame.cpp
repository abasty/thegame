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
#include <SDL/SDL_mixer.h>

#include "CEngine.h"

#include "CGame.h"
#include "CSimpleLevel.h"
#include "CBarrelLevel.h"
#include "CIntroLevel.h"

using namespace d3;

CGame *Game = NULL;

CGame::CGame(int argc, char *argv[]) : Score(0), Record(5000)
{
    _automata = new CAutomata(getAutomataRecords(), this);

    Engine = new CEngine(argc, argv);
    Engine->driver->setTextureCreationFlag(ETCF_ALWAYS_16_BIT, true);
    //	Engine->driver->setTextureCreationFlag(ETCF_CREATE_MIP_MAPS, false);
    Engine->device->setWindowCaption(L"The Game");
    Engine->registerForEvents(this);
    isRunning = false;
}

CGame::~CGame()
{
    Engine->unRegisterForEvents(this);
    delete Engine;
}

s32 CGame::runLoop()
{
    isRunning = true;
    transition(ET_START);
    while (isRunning)
    {
        if (!Engine->driver || !Engine->device->run())
            transition(ET_ERROR);
        else
            transition(Engine->runLoop());
    }
    return exitStatus;
}

void CGame::exitLoop(s32 status)
{
    isRunning = false;
    exitStatus = status;
}

void CGame::enterState(SAutomataRecord *s, void *data)
{
    switch (getState())
    {
    // create levels when entering
    case ES_INTRO:
        Engine->runLevel(new CIntroLevel());
        break;

    case ES_PLAY:
        Engine->runLevel(new CBarrelLevel());
        break;

    // ES_END is a not a level but a state to quit the game
    case ES_END:
        exitLoop();
        break;
    }
}

void CGame::exitState(SAutomataRecord *s, void *data)
{
    // delete real levels when exiting
    switch (getState())
    {
    case ES_INTRO:
    case ES_PLAY:
        Engine->exitCurrentLevel();
        break;
    }
}

bool CGame::handleEvent(const SEvent &event)
{
    switch (event.EventType)
    {
    case EET_KEY_INPUT_EVENT:
    {
        // Pressing ESC in the game has different behavior but stops the current level.
        // As it is declared here, it overrides level events.
        if (event.KeyInput.Key == 27 && event.KeyInput.PressedDown)
        {
            Engine->exitLoop(ET_STOP);
            return true;
        }
    }

    default:
        return false;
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

int main(int argc, char **argv)
{
    bool debugPlay = false;

    /*int argcCopy = argc;
    char** argVCopy = argv;
    int option_index;
    int c;


    while ((c = getopt_long(argcCopy, argVCopy, "p", NULL, &option_index)) != -1)
    {
        if (c == 'p')
        {
            debugPlay = true;
            break;
        }
    }*/
    debugPlay = true;

    Game = new CGame(argc, argv);
    if (debugPlay)
        Game->transition(CGame::ET_START);
    Game->runLoop();
    delete Game;

    return EXIT_SUCCESS;
}
