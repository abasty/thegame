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
#include "level.h"

using namespace d3;
 
class CGame : public CEngine
{
public:
	bool stopGame;

	CGame(int argc, char* argv[]);
	virtual bool event(const SEvent& event);
};

CGame::CGame(int argc, char* argv[]) : CEngine(argc, argv)
{
	stopGame = false;
	Device->setWindowCaption(L"The Game");	
}

bool CGame::event(const SEvent& event)
{
	switch (event.EventType)
	{
		case EET_MOUSE_INPUT_EVENT:
			return false;
			break;
		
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
				stopGame = false;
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

int main (int argc, char **argv)
{
	Engine = new CGame(argc, argv);
	
	while (!(((CGame*) Engine)->stopGame))
	{
		((CGame*) Engine)->stopGame = true;
		Engine->start(new CBarrelLevel());
		delete Engine->Level;
	}
	delete Engine;

	return EXIT_SUCCESS;
}
