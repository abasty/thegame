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
#include "CEngine.h"

using namespace irr;
using namespace irr::core;

namespace d3
{
	
class CState;

typedef stringc TTransitionName;
typedef stringc TStateName;
typedef map<TTransitionName, TStateName> TransitionToStateNameMap;
typedef map<TTransitionName, CState*> TransitionToStateMap;
typedef map<TStateName, CState*> StateNameToStateMap;

class CState
{
private:
	TransitionToStateNameMap _TransitionStrings;
	TransitionToStateMap _transitions;
	TStateName _name;

public:
	CState()
	{
	}

	virtual ~CState()
	{
		_TransitionStrings.clear();
		_transitions.clear();
	}

	void setName(const TStateName& stateName)
	{
		_name = stateName;
	}

	CState* addTransition(const TTransitionName& transitionName, const TStateName& stateName)
	{
		_TransitionStrings[transitionName] = stateName;
		return this;
	}

	bool compile(const StateNameToStateMap& stateNameToStateMap)
	{
		TransitionToStateNameMap::Iterator t;
		bool canCompile = true;

		for(t = _TransitionStrings.getIterator(); !t.atEnd(); t++)
		{
			StateNameToStateMap::Iterator s = stateNameToStateMap.find(t.getNode()->getValue());

			if (s.atEnd())
			{
				// TODO Log
				Engine->Device->getLogger()->log("state does not exist.", ELL_WARNING);

				canCompile = false;
			}
			else
			{
				_transitions[t.getNode()->getKey()] = s.getNode()->getValue();
			}
		}

		_TransitionStrings.clear();

		return canCompile;
	}

	CState* getNextState(const TTransitionName& transitionName)
	{
		return _transitions[transitionName];
	}

	virtual void enter(const TTransitionName& transitionName)
	{
		//cout << "Entering in " << _name << " with transition ." << transitionName << "." << endl;

	}

	virtual void exit(const TTransitionName& transitionName)
	{
		//cout << "Exiting from " << _name << " with transition ." << transitionName << "." << endl;
	}
};

class CHAutomata
{
private:
	StateNameToStateMap _states;
	CState* _currentState;
	bool _isCompiled;

public:

	CHAutomata()
	{
		_currentState = 0;
		_isCompiled = false;
	}

	virtual ~CHAutomata()
	{
		StateNameToStateMap::Iterator s;

		for(s = _states.getIterator(); !s.atEnd(); s++)
			delete s.getNode()->getValue();

		_states.clear();
	}

	CState* addState(const TStateName& stateName, CState* state)
	{
		_states[stateName] = state;
		state->setName(stateName);
		return state;
	}

	bool compile()
	{
		if (!_isCompiled)
		{
			StateNameToStateMap::Iterator s;
			bool canCompile = true;

			for(s = _states.getIterator(); !s.atEnd(); s++)
				canCompile &= s.getNode()->getValue()->compile(_states);

			_isCompiled = canCompile;
		}

		return _isCompiled;
	}

	CState* step(const TTransitionName& transitionName)
	{
		CState* nextState;

		if (!_isCompiled || _currentState == 0)
			return 0;

		nextState = _currentState->getNextState(transitionName);

		if (nextState)
		{
			if (_currentState)
				_currentState->exit(transitionName);
			_currentState = nextState;
			_currentState->enter(transitionName);
		}
		else
		{
			//cout << "No transition " << transitionName << " for current state" << endl;
		}

		return nextState;
	}

	CState* start(const TStateName& stateName, const TTransitionName& transitionName)
	{
		CState* startState;

		if (!_isCompiled && !compile())
			return 0;

		startState = _states[stateName];

		if (startState == 0)
		{
			//cout << "No start state " << stateName << endl;
			return 0;
		}

		_currentState = startState;
		_currentState->enter(transitionName);

		return startState;
	}
};

}

#endif /*CAUTOMATA_H_*/
