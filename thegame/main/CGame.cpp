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

using namespace d3;

CGame* Game = NULL;

CGame::CGame(int argc, char* argv[]) : StopGame(false), Score(0), Record(5000)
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

bool CGame::event(const SEvent& event)
{
	switch (event.EventType)
	{
		case EET_KEY_INPUT_EVENT:
		{
			if (event.KeyInput.Key == 27)
			{
				Engine->stop();
				return true;
			}
			else if (event.KeyInput.Key == ' ' && !event.KeyInput.PressedDown)
			{
				Engine->stop();
				StopGame = false;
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

int main (int argc, char **argv)
{
	Game = new CGame(argc, argv);
	while (!Game->StopGame)
	{
		Game->StopGame = true;
		new CBarrelLevel();
		Engine->start();	// stopped in event handler for now
		delete Engine->Level;
	}
	delete Game;

	return EXIT_SUCCESS;
}
