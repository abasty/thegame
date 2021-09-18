/*
 * CLuaContext.cpp
 *
 *  Created on: 8 mars 2011
 *      Author: alain
 */

#include "irrlicht.h"
#include "CEngine.h"
#include "CLuaContext.h"

using namespace irr;
using namespace irr::core;
using namespace irr::io;

namespace d3
{

#define IREADFILE_BUFFER_SIZE	1024

struct SLuaReadFile
{
    IReadFile* file;
    char buffer[IREADFILE_BUFFER_SIZE];
};

const char* lua_IReadFile_reader(lua_State *L, void *data, size_t *size)
{
    SLuaReadFile* rf = (SLuaReadFile*) data;
    *size = (size_t) rf->file->read(rf->buffer, IREADFILE_BUFFER_SIZE);
    return rf->buffer;
}

int CLuaContext::_tryFile(const c8* filename)
{
    int status;
    SLuaReadFile rf;

    rf.file = Engine->Device->getFileSystem()->createAndOpenFile((const c8*) filename);

    if (!rf.file)
        return -1;

    status = lua_load(L, lua_IReadFile_reader, (void*) &rf, filename, NULL) || lua_pcall(L, 0, 0, 0);

    if (status)
    {
        const char* error = luaL_checkstring(L, -1);
        Engine->Device->getLogger()->log("Error", error, ELL_ERROR);
    }

    rf.file->drop();

    return status;
}

bool CLuaContext::isValid()
{
    return L != 0;
}

int CLuaContext::doFile(const c8* filename)
{
    if (isValid())
    {
        core::stringc source(filename);
        core::stringc dest;

        core::cutFilenameExtension(dest, source);
        // try lua, luc
        if (_tryFile((dest + ".lua").c_str()) >= 0)
            return 0;

        if (_tryFile((dest + ".luc").c_str()) >= 0)
            return 0;
    }

    Engine->Device->getLogger()->log("Cannot open script file", filename, ELL_ERROR);

    return -1;
}

int CLuaContext::_get(const c8* name)
{
    stringc f("return ");
    f += name;
    return luaL_loadstring(L, f.c_str()) || lua_pcall(L, 0, 1, 0) || lua_isnil(L, -1);
}

bool CLuaContext::getAsBoolean(const c8* name, bool defaultValue)
{
    bool value = _get(name) == 0 ? (bool) lua_toboolean(L, -1) : defaultValue;
    lua_pop(L, 1);
    return value;
}

u32 CLuaContext::getAsInteger(const c8* name, u32 defaultValue)
{
    u32 value = _get(name) == 0 ? (u32) lua_tointeger(L, -1) : defaultValue;
    lua_pop(L, 1);
    return value;
}

f32 CLuaContext::getAsFloat(const c8* name, f32 defaultValue)
{
    f32 value = _get(name) == 0 ? (f32) lua_tonumber(L, -1) : defaultValue;
    lua_pop(L, 1);
    return value;
}

c8* CLuaContext::getAsString(const c8* name, const c8* defaultValue)
{
    if (_stringValue)
        free(_stringValue);
    _stringValue = _get(name) == 0 ? strdup(lua_tostring(L, -1)) : strdup(defaultValue);
    lua_pop(L, 1);
    return _stringValue;
}

CLuaContext::CLuaContext(const c8* filename) : _stringValue(0)
{
    L = luaL_newstate();
    if (!L)
        return;

    luaL_openlibs(L);

    if (filename)
        doFile(filename);
}

CLuaContext::~CLuaContext()
{
    if (L)
        lua_close(L);

    if (_stringValue)
        free(_stringValue);
}

}
