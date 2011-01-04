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
#include "IAutomata.h"

using namespace irr;
using namespace irr::core;

namespace d3
{
	
class CAutomata;

// The CAutomataGraph class just implements static automata graph in a more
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

// The CAutomata class implements a IAutomata interface : storage class for an
// automata graph, constructors, and transition functions. CAutomata does *not*
// provide implementation for exitState() and enterState(). You must provide
// a valid IAutomata interfaced object that implements these two functions.
// CAutomata delegates these two functions to _automataInterface while _automataInterface
// generally delegates transition and getState functions to the CAutomata object.

class CAutomata : implements IAutomata
{
private:
	CAutomataGraph* graph;
	bool isGraphPrivate;
	IAutomata* _automataInterface;
	s32 state;

public:
	// To share the same automata graph between several objects use this
	// constructor after creating a CAutomataGraph.
	CAutomata(CAutomataGraph* automataGraph, IAutomata* automataInterface);

	// If the automata graph is private to one and only one object, this
	// constructor may be used instead. This will auto-create the graph
	// from the records. When the automata will be destroyed, the graph will
	// be destroyed too.
	CAutomata(SAutomataRecord* automataRecords, IAutomata* automataInterface);

	virtual ~CAutomata();
	
	virtual void transition(s32 delta);
	virtual void transition(s32 delta, void* data);
	virtual s32 getState();
	virtual void enterState(SAutomataRecord* s, void* data);
	virtual void exitState(SAutomataRecord* s, void* data);
};

}

#endif /*CAUTOMATA_H_*/
