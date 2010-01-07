//
// C++ class: CLaser
//
// Description:
//
//
// Author: Alain Basty <alain.basty@free.fr>, (C) 2009
//
// Copyright: See COPYING file that comes with this distribution
//
//

#ifndef CLASER_H_
#define CLASER_H_

#include "CEntity.h"
#include "CGame.h"

using namespace d3;

class CLaser : public CEntity
{
public:
	u32 deathTime;
	
	CLaser(const vector3df& aStartPoint, const vector3df& aDirection);
	virtual ~CLaser();

	virtual void step(u32 t);
	virtual void collision(CEntity* e) {};
	virtual u32 getType() { return CGame::EET_LASER; };

private:
	vector3df StartPoint;
	vector3df Direction;
};

#endif /*CLASER_H_*/
