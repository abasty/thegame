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

#include "CEngine.h"

using namespace d3;

class CGame : public CEngine, public IEventSensible
{
public:
	enum E_ENTITY_TYPE {
		EET_UNKNOWN,
		EET_METEOR,
		EET_SPACECRAFT,
		EET_SHUTTLE,
		EET_LASER
	};
	
	bool stopGame;
	u32 score;
	u32 record;

	CGame(int argc, char* argv[]);
	virtual bool event(const SEvent& event);
	
	void addScore(u32 points);
	s32 getIdFromType(u32 type) { return 1 << type; };
};

extern CGame* Game;

#endif /*GAME_H_*/
