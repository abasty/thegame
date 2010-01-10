//
// C++ Interface: CEntity
//
// Description:
//
//
// Author: Alain Basty <alain.basty@free.fr>, (C) 2009
//
// Copyright: See COPYING file that comes with this distribution
//
//

#ifndef CENTITY_H_
#define CENTITY_H_

#include "irrlicht.h"
#include "ode/ode.h"

using namespace irr;
using namespace irr::core;
using namespace irr::scene;

namespace d3
{

class CEntity
{
public:
//	static u8 Type;
	ISceneNode* node;
	dBodyID bodyID;
	dGeomID geomID;
	bool removeFlag;
	
	CEntity();
	virtual ~CEntity();
	
	void addBody(const dMass *mass);
	void addBBoxBody(dSpaceID space, dReal total_mass);
	void updateFromBody();
	
	virtual u32 getType() = 0;
	virtual void step(u32 t) = 0;	
	virtual void collision(CEntity* e) = 0;	
};

}

#endif /*CENTITY_H_*/
