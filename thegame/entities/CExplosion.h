/*
 * CExplosion.h
 *
 *  Created on: 10 janv. 2011
 *      Author: alain
 */

#ifndef CEXPLOSION_H_
#define CEXPLOSION_H_

#include "CEntity.h"

#include "CGame.h"

using namespace irr;
using namespace irr::core;
using namespace irr::video;

using namespace d3;

class CExplosion : public CEntity
{
private:
    u32 _endTime;
    u32 _middleTime;
    IParticleSystemSceneNode *_particleNode;

    // From CEntity and IStepable
    virtual u32 getType() { return CGame::EET_EXPLOSION; };
    virtual u32 getNodeID() { return CGame::ENID_EXPLOSION; };

    virtual void beforeStep(u32 t){};
    virtual CEntity *collide(u32 t) { return 0; };
    virtual void collision(CEntity *e){};
    virtual void step(u32 t);

public:
    CExplosion(vector3df position, u32 duration, f32 radius, ITexture *texture);
    virtual ~CExplosion();
};

#endif /* CEXPLOSION_H_ */
