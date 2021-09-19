/*
 * IStepable.h
 *
 *  Created on: 5 janv. 2011
 *      Author: alain
 */

#ifndef ISTEPABLE_H_
#define ISTEPABLE_H_

#include "irrTypes.h"

class IStepable
{
public:
    virtual ~IStepable() {}
    virtual void step(irr::u32 t) = 0;
};

#endif /* ISTEPABLE_H_ */
