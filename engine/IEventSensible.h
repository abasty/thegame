//
// C++ Interface: IEventSensible
//
// Description:
//
//
// Author: Alain Basty <alain.basty@free.fr>, (C) 2009
//
// Copyright: See COPYING file that comes with this distribution
//
//

#ifndef IEVENTSENSIBLE_H_
#define IEVENTSENSIBLE_H_

#include "irrlicht.h"

using namespace irr;

namespace d3
{
	
class IEventSensible
{
public:
	IEventSensible();
	virtual ~IEventSensible();
	
	virtual bool event(const SEvent& event) = 0;
};

}
#endif /*IEVENTSENSIBLE_H_*/
