//
// C++ Interface: CAutomata
//
// Description:
//
//
// Author: Alain Basty <alain.basty@free.fr>, (C) 2009
//
// Copyright: See COPYING file that comes with this distribution
//
//

#ifndef CAUTOMATA_H_
#define CAUTOMATA_H_

#include "irrlicht.h"

using namespace irr;
using namespace irr::core;

namespace d3
{

class CAutomata
{
public:

	struct SDelta
	{
		u32 from;
		u32 delta;
		u32 to;
	};
	
	CAutomata(SDelta* aG) : stateTime(-1), state(0), G(aG)
	{
		// TODO: compute I, index array to states in G
		delta(0);
	}
	
	void delta(u32 d)
	{
		for (SDelta* s = I[state]; s->from == state; s++)
		{
			if (s->delta == d)
			{
				exit(s);
				enter(s);
			}
		}
	}
	
	// TODO: the following methods must be pure virtual and overriden in derivated classes
	virtual void enter(SDelta* s) {};
	virtual void exit(SDelta* s) {};

private:
	u32 stateTime;
	u32 state;
	
	SDelta* G;
	SDelta* I[];
};

}

#endif /*CAUTOMATA_H_*/
