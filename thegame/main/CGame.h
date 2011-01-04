//
// C++ class: CGame
//
// Description:
//
//
// Author: Alain Basty <alain.basty@free.fr>, (C) 2009
//
// Copyright: See COPYING file that comes with this distribution
//
//

#ifndef GAME_H_
#define GAME_H_

// TODO: delete automatic behavior : register instead (for example for event handling)

#include "CppInterface.h"

#include "CEngine.h"
#include "IEventHandler.h"
#include "ILoop.h"
#include "CAutomata.h"

using namespace d3;

class CGame : public IEventHandler, public ILoop, implements IAutomata, implements IAutomataEngine
{
private:
	IAutomataEngine* _automata;

public:
	// TODO this type should not be enum but matched to Irrlicht ID (i.e. flags) and must go to the level definition, not the game/engine
	enum E_ENTITY_TYPE {
		EET_UNKNOWN,
		EET_METEOR,
		EET_SPACECRAFT,
		EET_SHUTTLE,
		EET_LASER
	};
	
	u32 Score;
	u32 Record;

	CGame(int argc, char* argv[]);
	virtual ~CGame();

	// IEventSensible
	virtual bool handleEvent(const SEvent& event);

	// CAutomata
	enum E_STATE {
		ES_START,				// virtual start state
		ES_INTRO,				// the intro state
		ES_PLAY,				// the playing state
		ES_END					// virtual end state
	};

	enum E_TRANSITION {
		ET_START,				// Start a level
		ET_STOP					// Stop current level
	};

	static SAutomataRecord* getAutomataRecords()
	{
		static SAutomataRecord automataRecords[] =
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

		return automataRecords;
	}

	// IAutomataEngine wrapper
	virtual void transition(s32 delta) { _automata->transition(delta); };
	virtual void transition(s32 delta, void* data) { _automata->transition(delta, data); };
	virtual s32 getState() { return _automata->getState(); };

	// IAutomata
	virtual void enterState(SAutomataRecord* s, void* data);
	virtual void exitState(SAutomataRecord* s, void* data);

	// CGame
	void addScore(u32 points);
	s32 getIdFromType(u32 type) { return 1 << type; };

	// IRunnable
	virtual s32 runLoop();
	virtual void exitLoop(s32 status = -1);
};

extern CGame* Game;

#endif /*GAME_H_*/
