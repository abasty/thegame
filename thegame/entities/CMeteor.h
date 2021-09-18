//
// C++ class: CMeteor
//
// Description:
//
//
// Author: Alain Basty <alain.basty@free.fr>, (C) 2009
//
// Copyright: See COPYING file that comes with this distribution
//
//
#ifndef METEOR_H
#define METEOR_H

#include "CppInterface.h"

#include "irrlicht.h"
#include "ode/ode.h"

#include "CEngine.h"
#include "CEntity.h"
#include "CAutomata.h"
#include "CRandomGenerator.h"

#include "CGame.h"

using namespace irr;
using namespace irr::core;
using namespace irr::scene;

class CMeteorShared;

class CMeteor : public CEntity
{
private:
    video::ITexture *_texture;
    video::ITexture *_fireTexture;
    IParticleSystemSceneNode *_fireEffect;
    u32 _explosionLevel;
    u32 _endTime;

    void addFireEffect();
    video::ITexture *getFireTexture();

public:
    enum E_TRANSITION
    {
        ET_SMALL_COLLISION,
        ET_END_TIME_REACHED,
        ET_BIG_COLLISION,
    };

    enum E_STATE
    {
        ES_ALIVE,
        ES_FIRED,
        ES_EXPLODED,
        ES_DIED
    };

    E_STATE state;
    void transition(const E_TRANSITION t, void *data = 0);
    void enterState(const E_STATE s, const E_TRANSITION t, void *data);

    CMeteor(IMesh *mesh, const vector3df &position);
    virtual ~CMeteor();

    // Fields shared by all CMeteor instances
    static CMeteorShared *shared;

    // From CEntity
    virtual void beforeStep(u32 t){};
    virtual CEntity *collide(u32 t) { return 0; };
    virtual void collision(CEntity *e);
    virtual void step(u32 t);

    virtual u32 getType() { return CGame::EET_METEOR; };
    virtual u32 getNodeID() { return CGame::ENID_METEOR; };
};

class CMeteorShared
{
private:
    friend class CMeteor;
    CRandomGenerator _random;
};

#endif
