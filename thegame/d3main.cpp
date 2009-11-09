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

class CGame : public CCore
{
public:
	CGame(int argc, char* argv[]);
//	~CGame();

	virtual void gameStep(u32 t);
	
};

CGame::CGame(int argc, char* argv[]) : CCore(argc, argv, NULL)
{
}

void CGame::gameStep(u32 t)
{
	// Call Lua game logic
	lua_getglobal(L, "game");
	if (lua_type(L, -1) != LUA_TTABLE)
	{
		lua_pop(L, 1);
		return;
	}
	lua_getfield(L, -1, "step");
	if (lua_type(L, -1) != LUA_TFUNCTION)
	{
		lua_pop(L, 2);
		return;
	}
	lua_pushvalue(L, -2);
	lua_pushinteger(L, t);
	lua_call(L, 2, 0);
	lua_pop(L, 1);
/*
	// Run ODE integrator (i.e. move ODE bodies) and update irrlicht nodes (+ associated ODE geometries or done in updateGeoms?)
	if (PhysicsWorldID)
		dWorldQuickStep(PhysicsWorldID, FrameDeltaTimeS * Timer->getSpeed());
	// Update irrlicht nodes from bodies. Also update geometries associated with bodies
	updateNodes();
	
	// Update bones in irrlicht nodes
	updateBones();
	
	// Update geometries associated with irrlicth nodes and bones
	updateGeoms();

	// TODO: Collision detection. This will update again irrlicht nodes (avoiding collision, create FX, call collision callbacks, etc)
	if (PhysicsHitboxesSpaceID)
		dSpaceCollide(PhysicsHitboxesSpaceID, 0, &CCore::hitboxesCallback);
		
*/
}

int main (int argc, char **argv)
{
	printf("d3cpp with cpp extensions\n");
	D3 = new CGame(argc, argv);
	D3->run();
	delete D3;

	return EXIT_SUCCESS;
}
