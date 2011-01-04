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
	
class CAutomata;

// SAutomataRecord is the base type for each line of an automata definition.
//
// An automata definition is an array of automata records. Each automata
// record describes a transition from a state to another one given the delta
// value of the transition. The automata records in the automata definition
// *must* be grouped by state and ordered by growing state values. The last
// record in an automata definition must have its fromState equal to
// CAutomata::ES_NONE.
//
// Automata definitions can be declared as static members of classes that need
// an automata, then defined later in the implementation section of the class.
// Once a CAutomataGraph is created from this automata definition, all instances
// of the class can share this graph (see CAutomata first constructor).

struct SAutomataRecord
{
	s32 fromState;
	s32 delta;
	s32 toState;
};

// The CAutomataGraph class just implements  static automata graph in a more
// efficient way that that automata records.

class CAutomataGraph
{
private:
	SAutomataRecord ** stateIndexes;
	friend class CAutomata;

public:
	// Thic constructor create an automata graph from an automata definition.
	CAutomataGraph(SAutomataRecord* automataRecords);
	virtual ~CAutomataGraph();
};

// The CAutomata class implements a simple automata, based on a automata a
// CAutomataGraph. Use delta() to make

class CAutomata
{
private:
	CAutomataGraph* graph;
	bool isGraphPrivate;

public:
	enum E_STATE {
		ES_NONE = -1
	};

	enum E_TRANSITION {
		ET_NONE = -1,
		ET_ERROR = -2
	};

	s32 state;

	// To share the same automata graph between several objects use this
	// constructor after creating a CAutomataGraph.
	CAutomata(CAutomataGraph* automataGraph);

	// If the automata graph is private to one and only one object, this
	// constructor may be used instead. This will auto-create the graph
	// from the records. When the automata will be destroyed, the graph will
	// be destroyed too.
	CAutomata(SAutomataRecord* automataRecords);

	virtual ~CAutomata();
	
	virtual void transition(s32 delta);
	virtual void transition(s32 delta, void* data);
	virtual void enterState(SAutomataRecord* s, void* data) = 0;
	virtual void exitState(SAutomataRecord* s, void* data) = 0;
};

}

#endif /*CAUTOMATA_H_*/
