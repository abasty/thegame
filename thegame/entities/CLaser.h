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

using namespace irr;
using namespace irr::video;
using namespace d3;

class CLaser : public CEntity
{
private:
    vector3df _startPoint;
    vector3df _speedVector;
    vector3df _lastPoint;
    vector3df _halfSizeVector;
    u32 _startTime;
    u32 _deathTime;

public:
    CLaser(const vector3df &aPosition, const vector3df &aRotation, ITexture *texture, const dimension2df &aSize = dimension2df(1, 15), f32 aSpeed = 500);
    virtual ~CLaser();

    // From CEntity and IStepable
    virtual void beforeStep(u32 t){};
    virtual CEntity *collide(u32 t);
    virtual void collision(CEntity *e){};
    virtual void step(u32 t);

    virtual u32 getType() { return CGame::EET_LASER; };
    virtual u32 getNodeID() { return CGame::ENID_LASER; };
};

#endif /*CLASER_H_*/
