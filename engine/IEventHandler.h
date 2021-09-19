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

#ifndef IEVENTHANDLER_H_
#define IEVENTHANDLER_H_

#include "IEventReceiver.h"

class IEventHandler
{
public:
    virtual ~IEventHandler() {}
    virtual bool handleEvent(const irr::SEvent &event) = 0;
};

#endif /*IEVENTHANDLER_H_*/
