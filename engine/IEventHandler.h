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

#include "CppInterface.h"
#include "IEventReceiver.h"

namespace d3
{

DeclareInterface(IEventHandler)
    virtual bool handleEvent(const irr::SEvent& event) = 0;
EndInterface

}
#endif /*IEVENTHANDLER_H_*/
