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


#include "CEngine.h"
#include "CAutomata.h"

using namespace d3;

class CGame : public IEventSensible
{
public:
	// TODO this type should not be enum but matched to Irrlicht ID (i.e. flags) and must go to the level definition, not the game/engine
	enum E_ENTITY_TYPE {
		EET_UNKNOWN,
		EET_METEOR,
		EET_SPACECRAFT,
		EET_SHUTTLE,
		EET_LASER
	};
	
	static SAutomataRecord automataDefinition[];


	bool isRunning;
	u32 Score;
	u32 Record;

	CGame(int argc, char* argv[]);
	virtual ~CGame();
	virtual bool event(const SEvent& event);
	
	void addScore(u32 points);
	s32 getIdFromType(u32 type) { return 1 << type; };
};

extern CGame* Game;

#endif /*GAME_H_*/
