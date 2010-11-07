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
	{ CGame::ES_START, CGame::ET_START, CGame::ES_INTRO },

	{ CGame::ES_INTRO, CGame::ET_START, CGame::ES_PLAY },
	{ CGame::ES_INTRO, CGame::ET_STOP, CGame::ES_END },

	{ CGame::ES_PLAY, CGame::ET_STOP, CGame::ES_INTRO },

	{ CGame::ES_END, CAutomata::ET_NONE, CAutomata::ES_NONE },

	{ CAutomata::ES_NONE, CAutomata::ET_NONE, CAutomata::ES_NONE },
};

CGame::CGame(int argc, char* argv[]) : CAutomata(CGame::automataDefinition), isRunning(false), Score(0), Record(5000)
{
	Engine = new CEngine(argc, argv);
	Engine->Device->setWindowCaption(L"The Game");
	Engine->registerForEvents(this);
}

CGame::~CGame()
{
	Engine->unRegisterForEvents(this);
	delete Engine;
}

void CGame::enter(SAutomataRecord* s, void* data)
{
	switch (state)
	{
		// create levels when entering
		case ES_INTRO:
			Engine->Level = new CIntroLevel();
			break;

		case ES_PLAY:
			Engine->Level = new CBarrelLevel();
			break;

		// ES_END is a not a level but a state to quit the game
		case ES_END:
			stop();
			break;
	}
}

void CGame::exit(SAutomataRecord* s, void* data)
{
	// delete levels when exiting
	switch (state)
	{
		case ES_INTRO:
		case ES_PLAY:
			delete Engine->Level;
			break;
	}
}

bool CGame::event(const SEvent& event)
{
	switch (event.EventType)
	{
		case EET_KEY_INPUT_EVENT:
		{
			// Pressing ESC in the game has different behavior but stops the current level.
			// As it is declared here, it overrides level events.
			if (event.KeyInput.Key == 27 && event.KeyInput.PressedDown)
			{
				Engine->stop(ET_STOP);
				return true;
			}
			return false;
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

void CGame::start()
{
	isRunning = true;
	delta(ET_START);
	while (isRunning && Engine->Device->run() && Engine->Driver)
	{
		Game->delta(Engine->start());
	}
}

void CGame::stop()
{
	isRunning = false;
}

int main (int argc, char **argv)
{
	Game = new CGame(argc, argv);
	Game->start();
	delete Game;

	return EXIT_SUCCESS;
}


