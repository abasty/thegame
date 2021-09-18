/*
 * IStepable.h
 *
 *  Created on: 5 janv. 2011
 *      Author: alain
 */

#ifndef ISTEPABLE_H_
#define ISTEPABLE_H_

#include "CppInterface.h"
#include "irrTypes.h"

DeclareInterface(IStepable)
    virtual void step(irr::u32 t) = 0;
EndInterface

#endif /* ISTEPABLE_H_ */
