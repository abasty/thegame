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

namespace d3
{

class CAutomataTransition
{
	int value;
	int state;
	CAutomataTransition* next;
	
public:
	CAutomataTransition(int aValue, int aState, CAutomataTransition* aNext) : value(aValue), state(aState), next(aNext) { }
};

class CAutomataState
{
	CAutomataTransition* firstTransition;
public:
	CAutomataState(CAutomataTransition* theFirstTransition) : firstTransition(theFirstTransition) {};
};

/*
{ 
	{ 0, { { 10, 0 }, { 12, 1 } } },
	{ 1, { { 10, 0 } } }
}*/

class CAutomata
{
public:
	int state;
	
	CAutomata();
	virtual ~CAutomata();
};

}

#endif /*CAUTOMATA_H_*/
