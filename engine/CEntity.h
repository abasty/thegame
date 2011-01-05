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
#include "IStepable.h"

using namespace irr;
using namespace irr::core;
using namespace irr::scene;

namespace d3
{

class CEntity : public IStepable
{
private:
	void addBody(const dMass *mass);

public:
//	static u8 Type;
	ISceneNode* node;
	dBodyID bodyID;
	dGeomID geomID;
	bool removeFlag;
	
	CEntity();
	virtual ~CEntity();
	
	void addBBoxPhysics(dSpaceID space, dReal total_mass, bool linked = true, ISceneNode* sceneNode = 0);
	void updateNodeFromPhysics();
	void updateGeomFromNode();
	
	virtual u32 getType() = 0;
	virtual void collision(CEntity* e) = 0;	
};

}

#endif /*CENTITY_H_*/
