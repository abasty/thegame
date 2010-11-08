/*
 * IRunnable.h
 *
 *  Created on: Nov 8, 2010
 *      Author: alain
 */

#ifndef IRUNNABLE_H_
#define IRUNNABLE_H_

#include "irrTypes.h"

using namespace irr;

namespace d3 {

// A runnable object must implement a run() method that should run a loop until isRunning becomes false
// and that returns exitStatus. It must also implements an exit)( method that store the exit status in
// exitStatus and set isRunning to false.

class IRunnable
{
public:
	bool isRunning;
	s32 exitStatus;

	virtual s32 run() = 0;
	virtual void exit(s32 status = -1) = 0;
};

}

#endif /* IRUNNABLE_H_ */
