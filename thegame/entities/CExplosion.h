/*
 * CExplosion.h
 *
 *  Created on: 10 janv. 2011
 *      Author: alain
 */

#ifndef CEXPLOSION_H_
#define CEXPLOSION_H_

#include "CEntity.h"

using namespace d3;

class CExplosion : public CEntity
{
private:
	// From CEntity and IStepable
	virtual void step(u32 t) {};
	virtual u32 getType() { return 0; };
	virtual void collision(CEntity* e) {};

public:
	CExplosion();
	virtual ~CExplosion();
};

#endif /* CEXPLOSION_H_ */
