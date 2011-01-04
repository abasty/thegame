//
// C++ Implementation: CAutomata
//
// Description:
//
//
// Author: Alain Basty <alain.basty@free.fr>, (C) 2009
//
// Copyright: See COPYING file that comes with this distribution
//
//

#include "CAutomata.h"

namespace d3
{

CAutomataGraph::CAutomataGraph(SAutomataRecord* automataRecords)
{
	// get the state with max value
	s32 maxState = CAutomata::ES_NONE;
	for (SAutomataRecord* s = automataRecords; s->fromState != CAutomata::ES_NONE; s++)
		if (s->fromState > maxState)
			maxState = s->fromState;

	// For each state in the automata, create a pointer on the first transition
	// record for this state.
	if (maxState != CAutomata::ES_NONE)
	{
		stateIndexes = new SAutomataRecord*[maxState + 1]; // +1 is because of state 0
		s32 currentState = CAutomata::ES_NONE;
		SAutomataRecord **i = stateIndexes;
		for (SAutomataRecord* s = automataRecords; s->fromState != CAutomata::ES_NONE; s++)
		{
			if (s->fromState != currentState)
			{
				currentState = s->fromState;
				*i++ = s;
			}
		}
	}
}

CAutomataGraph::~CAutomataGraph()
{
	delete[] stateIndexes;
}

CAutomata::CAutomata(CAutomataGraph *automataGraph, IAutomata *automataInterface) : graph(automataGraph), isGraphPrivate(false), _automataInterface(automataInterface), state(0)
{
}

CAutomata::CAutomata(SAutomataRecord *automataRecords, IAutomata *automataInterface)  : isGraphPrivate(true), _automataInterface(automataInterface), state(0)
{
	graph = new CAutomataGraph(automataRecords);
}

CAutomata::~CAutomata()
{
	if (isGraphPrivate)
		delete graph;
}

void CAutomata::transition(s32 delta)
{
	transition(delta, 0);
}

void CAutomata::transition(s32 delta, void* data)
{
	for (SAutomataRecord* s = graph->stateIndexes[state]; s->fromState == state; s++)
	{
		if (s->delta == delta)
		{
			exitState(s, data);
			state = s->toState;
			enterState(s, data);
			return;
		}
	}
}

void CAutomata::enterState(SAutomataRecord* s, void* data)
{
	_automataInterface->enterState(s, data);
}

void CAutomata::exitState(SAutomataRecord* s, void* data)
{
	_automataInterface->exitState(s, data);
}

s32 CAutomata::getState()
{
	return state;
}

}
