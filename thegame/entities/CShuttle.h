#ifndef CSHUTTLE_H_
#define CSHUTTLE_H_

#include "CppInterface.h"

#include "CEntity.h"
#include "IAutomata.h"
#include "CAutomata.h"
#include "CRandomGenerator.h"

#include "CGame.h"

using namespace d3;

class CShuttle : public CEntity, implements IAutomata, implements IAutomataEngine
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

    // CAutomata
    enum E_TRANSITION
    {
        ET_START
    };

    enum E_STATE
    {
        ES_START
    };

    static SAutomataRecord *getAutomataRecords()
    {
        static SAutomataRecord automataRecords[] =
            {
                {CShuttle::ES_START, CShuttle::ET_START, CShuttle::ES_START},
                {CGame::ES_NONE, CGame::ET_NONE, CGame::ES_NONE},
            };

        return automataRecords;
    }

    // IAutomataEngine wrapper
    virtual void transition(s32 delta, void *data = 0) { _automata->transition(delta, data); };
    virtual s32 getState() { return _automata->getState(); };

    // IAutomata
    virtual void enterState(SAutomataRecord *s, void *data){};
    virtual void exitState(SAutomataRecord *s, void *data){};

    // From CEntity and IStepable
    virtual void beforeStep(u32 t){};
    virtual CEntity *collide(u32 t) { return 0; };
    virtual void collision(CEntity *e);
    virtual void step(u32 t);

    virtual u32 getType() { return CGame::EET_SHUTTLE; };
    virtual u32 getNodeID() { return CGame::ENID_SHUTTLE; };
};

#endif /*CSHUTTLE_H_*/
