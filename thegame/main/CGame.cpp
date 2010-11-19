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

#include "CEngine.h"

#include "CGame.h"
#include "CBarrelLevel.h"
#include "CIntroLevel.h"

using namespace d3;

CGame* Game = NULL;

SAutomataRecord CGame::automataDefinition[] =
{
	// Virtual start state
	{ CGame::ES_START, CGame::ET_START, CGame::ES_INTRO },

	// Intro state
	{ CGame::ES_INTRO, CGame::ET_START, CGame::ES_PLAY },
	{ CGame::ES_INTRO, CGame::ET_STOP, CGame::ES_END },
	{ CGame::ES_INTRO, CGame::ET_ERROR, CGame::ES_END },

	// Playing state
	{ CGame::ES_PLAY, CGame::ET_STOP, CGame::ES_INTRO },
	{ CGame::ES_PLAY, CGame::ET_ERROR, CGame::ES_END },

	// Virtual end state
	{ CGame::ES_END, CGame::ET_NONE, CGame::ES_NONE },

	// End of state list
	{ CGame::ES_NONE, CGame::ET_NONE, CGame::ES_NONE },
};

CGame::CGame(int argc, char* argv[]) : CAutomata(CGame::automataDefinition), Score(0), Record(5000)
{
	Engine = new CEngine(argc, argv);
	Engine->Device->setWindowCaption(L"The Game");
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
		if (!Engine->Driver || !Engine->Device->run())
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

void CGame::enterState(SAutomataRecord* s, void* data)
{
	switch (state)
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

void CGame::exitState(SAutomataRecord* s, void* data)
{
	// delete real levels when exiting
	switch (state)
	{
		case ES_INTRO:
		case ES_PLAY:
			Engine->exitCurrentLevel();
			break;
	}
}

bool CGame::handleEvent(const SEvent& event)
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

int main (int argc, char **argv)
{
	Game = new CGame(argc, argv);
	Game->runLoop();
	delete Game;

	return EXIT_SUCCESS;
}


