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

using namespace d3;

class CCallbacks : public ICoreCallbacks
{
	virtual bool OnEvent(const SEvent& event)
	{
		return false;
	}
};

int DoSomethingSpecialInCpp(lua_State *L)
{
	printf("DoSomethingSpecialInCpp called from Lua\n");
	return 0;
}

int main (int argc, char **argv)
{
	printf("d3cpp with cpp extensions\n");
	D3 = new CCore(argc, argv, new CCallbacks());
	D3->luaRegister(DoSomethingSpecialInCpp, "DoSomethingSpecialInCpp");
	D3->run();
	delete D3;

	return EXIT_SUCCESS;
}
