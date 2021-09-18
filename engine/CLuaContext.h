/*
 * CLuaContext.h
 *
 *  Created on: 8 mars 2011
 *      Author: alain
 */

#ifndef CLUACONTEXT_H_
#define CLUACONTEXT_H_

#ifdef __cplusplus
     extern "C" {
#endif

#include "lua.h"
#include "lauxlib.h"
#include "lualib.h"

#ifdef __cplusplus
     }
#endif

# ifndef luaL_dobuffer
#  define luaL_dobuffer(L, s, sz) \
    (luaL_loadbuffer(L, (const char*)s, sz, (const char*)s) || lua_pcall(L, 0, LUA_MULTRET, 0))
# endif

namespace d3
{

class CLuaContext
{
private:
    lua_State *L;
    c8* _stringValue;
    int _tryFile(const c8* filename);
    int _get(const c8* name);

public:
    CLuaContext(const c8* filename = NULL);
    virtual ~CLuaContext();

    bool isValid();
    int doFile(const c8* filename);

    bool getAsBoolean(const c8* name, bool defaultValue = false);
    u32 getAsInteger(const c8* name, u32 defaultValue = 0);
    f32 getAsFloat(const c8* name, f32 defaultValue = 0.0f);
    c8* getAsString(const c8* name, const c8* defaultValue = "");
};

}

#endif /* CLUACONTEXT_H_ */
