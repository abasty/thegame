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
	CLaser(const vector3df& aPosition, const vector3df& aRotation, const dimension2df& aSize = dimension2df(1, 15), f32 aSpeed = 500);
	virtual ~CLaser();

	virtual void step(u32 t);
	virtual CEntity* collide(u32 t);
	virtual void collision(CEntity* e) {};

	virtual u32 getType() { return CGame::EET_LASER; };
	virtual u32 getNodeID() { return CGame::ENID_LASER; };

private:
	vector3df StartPoint;
	vector3df SpeedVector;
	vector3df LastPoint;
	vector3df HalfSizeVector;
	u32 StartTime;
	u32 DeathTime;
};

#endif /*CLASER_H_*/
