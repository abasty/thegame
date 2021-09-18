//
// C++ class: CGame
//
// Description:
//
//
// Author: Alain Basty <alain.basty@free.fr>, (C) 2009
//
// Copyright: See COPYING file that comes with this distribution
//
//

#ifndef GAME_H_
#define GAME_H_

#include "CppInterface.h"

#include "CEngine.h"
#include "IEventHandler.h"
#include "ILoop.h"
#include "CAutomata.h"

using namespace d3;

class CGame : implements IEventHandler, public ILoop, implements IAutomata, implements IAutomataEngine
{
private:
    IAutomataEngine *_automata;

public:
    enum E_ENTITY_TYPE
    {
        EET_UNKNOWN,
        EET_METEOR,
        EET_SPACECRAFT,
        EET_SPACESHIP,
        EET_SHUTTLE,
        EET_LASER,
        EET_EXPLOSION
    };

    enum E_NODE_ID
    {
        // Must be power of 2 to enable irrlicht collision test. Can be
        // or-ed in convenient shortcuts depending on the object type
        ENID_NONE = 0X0000,		  // node is not affected by irrlicht collision test
        ENID_LASERABLE = 0x0001,  // node is affected by laser irrlicht ray collision test
        ENID_TARGETABLE = 0x0002, // node is targetable by spacecraft

        // Convenient shortcuts to node ID
        ENID_METEOR = ENID_LASERABLE | ENID_TARGETABLE,
        ENID_SPACECRAFT = ENID_NONE,
        ENID_SPACESHIP = ENID_NONE,
        ENID_SHUTTLE = ENID_LASERABLE,
        ENID_LASER = ENID_NONE,
        ENID_EXPLOSION = ENID_NONE
    };

    u32 Score;
    u32 Record;

    CGame(int argc, char *argv[]);
    virtual ~CGame();

    // IEventSensible
    virtual bool handleEvent(const SEvent &event);

    // CAutomata
    enum E_STATE
    {
        ES_START, // virtual start state
        ES_INTRO, // the intro state
        ES_PLAY,  // the playing state
        ES_END	  // virtual end state
    };

    enum E_TRANSITION
    {
        ET_START, // Start a level
        ET_STOP	  // Stop current level
    };

    static SAutomataRecord *getAutomataRecords()
    {
        static SAutomataRecord automataRecords[] =
            {
                // Virtual start state
                {CGame::ES_START, CGame::ET_START, CGame::ES_INTRO},

                // Intro state
                {CGame::ES_INTRO, CGame::ET_START, CGame::ES_PLAY},
                {CGame::ES_INTRO, CGame::ET_STOP, CGame::ES_END},
                {CGame::ES_INTRO, CGame::ET_ERROR, CGame::ES_END},

                // Playing state
                {CGame::ES_PLAY, CGame::ET_STOP, CGame::ES_INTRO},
                {CGame::ES_PLAY, CGame::ET_ERROR, CGame::ES_END},

                // Virtual end state
                {CGame::ES_END, CGame::ET_NONE, CGame::ES_NONE},

                // End of state list
                {CGame::ES_NONE, CGame::ET_NONE, CGame::ES_NONE},
            };

        return automataRecords;
    }

    // IAutomataEngine wrapper
    virtual void transition(s32 delta, void *data = 0) { _automata->transition(delta, data); };
    virtual s32 getState() { return _automata->getState(); };

    // IAutomata
    virtual void enterState(SAutomataRecord *s, void *data);
    virtual void exitState(SAutomataRecord *s, void *data);

    // CGame
    void addScore(u32 points);

    // IRunnable
    virtual s32 runLoop();
    virtual void exitLoop(s32 status = -1);

    // SDL sound
    /* void startSound();
    void playSound(Mix_Chunk *, Uint8 distance);
    void pollSound();
    Mix_Music *stream;
    Mix_Chunk *laserSound;
    Mix_Chunk *impactSound;
    Mix_Chunk *bidonSound; */
};

extern CGame *Game;

#endif /*GAME_H_*/
