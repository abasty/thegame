/*
 * IAutomata.h
 *
 *  Created on: 4 janv. 2011
 *      Author: alain
 */

#ifndef IAUTOMATA_H_
#define IAUTOMATA_H_

#include "CppInterface.h"
#include "irrTypes.h"

using namespace irr;
using namespace irr::core;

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

#define EndAutomata                                                \
    {                                                              \
        IAutomata::ES_NONE, IAutomata::ET_NONE, IAutomata::ES_NONE \
    }

// The IAutomata interface defines a simple automata interface
DeclareInterface(IAutomataEngine) virtual void transition(s32 delta, void *data = 0) = 0;
virtual s32 getState() = 0;
EndInterface

    DeclareInterface(IAutomata) enum E_STATE { ES_NONE = -1
    };

enum E_TRANSITION
{
    ET_NONE = -1,
    ET_ERROR = -2
};

virtual void enterState(SAutomataRecord *s, void *data) = 0;
virtual void exitState(SAutomataRecord *s, void *data) = 0;
EndInterface

#endif /* IAUTOMATA_H_ */
