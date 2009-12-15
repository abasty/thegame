//
// C++ Implementation: IEventSensible
//
// Description:
//
//
// Author: Alain Basty <alain.basty@free.fr>, (C) 2009
//
// Copyright: See COPYING file that comes with this distribution
//
//

#include "IEventSensible.h"
#include "CEngine.h"

namespace d3
{
	
IEventSensible::IEventSensible()
{
	Engine->EventSensibleList.push_back(this);
}

IEventSensible::~IEventSensible()
{
	for(list<IEventSensible*>::Iterator i = Engine->EventSensibleList.begin(); i != Engine->EventSensibleList.end(); i++)
	{
		if (*i == this)
		{
			Engine->EventSensibleList.erase(i);
			break;
		}
	}
}

}
