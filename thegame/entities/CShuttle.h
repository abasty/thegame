#ifndef CSHUTTLE_H_
#define CSHUTTLE_H_

#include "CEntity.h"
#include "CRandomGenerator.h"

#include "CGame.h"

class CShuttle : public CEntity
{
private:
    IAutomataEngine *_automata;
    u32 _lastT;
    CRandomGenerator _meteorPosition;
    IMesh *_meteorMesh;
    video::ITexture *_fireTexture;

public:
    CShuttle();
    virtual ~CShuttle();

      // From CEntity and IStepable
    virtual void beforeStep(u32 t){};
    virtual CEntity *collide(u32 t) { return 0; };
    virtual void collision(CEntity *e);
    virtual void step(u32 t);

    virtual u32 getType() { return CGame::EET_SHUTTLE; };
    virtual u32 getNodeID() { return CGame::ENID_SHUTTLE; };
};

#endif /*CSHUTTLE_H_*/
