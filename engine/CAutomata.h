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
	
class IAutomata;
	
struct SAutomataDelta
{
	s32 from;
	s32 delta;
	s32 to;
};

class CAutomataGraph
{
private:
	SAutomataDelta* G;
	SAutomataDelta** I;
	friend class IAutomata;

public:
	CAutomataGraph(SAutomataDelta* aG) : G(aG)
	{
		s32 imax = -1;
		for (SAutomataDelta* s = G; s->from != (s32) -1; s++)
			if (s->from > imax)
				imax = s->from;
				
		if (imax != -1)
		{
			I = new SAutomataDelta*[imax + 1];
			s32 lastS = -1;
			SAutomataDelta** i = I; 
			for (SAutomataDelta* s = G; s->from != -1; s++)
			{
				if (s->from != lastS)
				{
					lastS = s->from;
					*i++ = s;
				}
			}
		}
	}
	
	virtual ~CAutomataGraph()
	{
		delete[] I;
	}
};

class IAutomata
{
private:
	CAutomataGraph* G;
	bool privateG;

public:
	s32 state;

	IAutomata(CAutomataGraph* aG) : G(aG), privateG(false), state(0)
	{
	}
	
	IAutomata(SAutomataDelta* aG) : privateG(true), state(0) 
	{
		G = new CAutomataGraph(aG);
	}
	
	virtual ~IAutomata()
	{
		if (privateG)
			delete G;
	}
	
	virtual void delta(s32 d, void* data)
	{
		for (SAutomataDelta* s = G->I[state]; s->from == state; s++)
		{
			if (s->delta == d)
			{
				exit(s, data);
				state = s->to;
				enter(s, data);
				return;
			}
		}
	}
	
	virtual void enter(SAutomataDelta* s, void* data) = 0;
	virtual void exit(SAutomataDelta* s, void* data) = 0;
};

}

#endif /*CAUTOMATA_H_*/
