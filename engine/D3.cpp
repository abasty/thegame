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

#include "CCore.h"
#include "irrlicht.h"

using namespace d3;

int main (int argc, char **argv)
{
	D3 = new CCore(argc, argv);
	D3->run();
	delete D3;

	return EXIT_SUCCESS;
}
