//
// C++ Implementation: D3
//
// Description:
//
//
// Author: Alain Basty <alain.basty@free.fr>, (C) 2008
//
// Copyright: See COPYING file that comes with this distribution
//
//

#include "CEngine.h"
#include "irrlicht.h"

using namespace d3;

int main (int argc, char **argv)
{
    Engine = new CEngine(argc, argv);
    new CLevel();
    Engine->start();
    delete Engine->level;
    delete Engine;

    return EXIT_SUCCESS;
}
