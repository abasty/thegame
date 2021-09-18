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
#include "CAutomata.h"

class CGame : public CEngine, implements IEventHandler
{
private:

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
        ENID_NONE = 0X0000,       // node is not affected by irrlicht collision test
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

    // IEventHandler
    virtual bool handleEvent(const SEvent &event);

    // Automata
    s32 state;

    enum E_STATE
    {
        ES_INTRO,
        ES_BARREL,
        ES_SIMPLE,
        ES_STOP,
    };

    // CGame
    void addScore(u32 points);
    void run(const E_STATE s);
};

extern CGame *Game;

#endif /*GAME_H_*/
