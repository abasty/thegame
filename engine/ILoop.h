/*
 * IRunnable.h
 *
 *  Created on: Nov 8, 2010
 *      Author: alain
 */

#ifndef ILOOP_H_
#define ILOOP_H_

#include "irrTypes.h"

using namespace irr;

namespace d3 {

// A ILoop object must implement a runLoop() method that should run a loop until isRunning becomes false
// and that returns exitStatus. It must also implements an exitLoop() method that stores the exit status in
// exitStatus and set isRunning to false.

class ILoop
{
protected:
    bool isRunning;
    s32 exitStatus;

public:

    virtual s32 runLoop() = 0;
    virtual void exitLoop(s32 status = -1) = 0;
};

}

#endif /* ILOOP_H_ */
