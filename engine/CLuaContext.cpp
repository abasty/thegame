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

	status = lua_load(L, lua_IReadFile_reader, (void*) &rf, filename) || lua_pcall(L, 0, 0, 0);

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
		// stack -1: filename string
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

void CLuaContext::get(const c8* name)
{
	luaL_dostring(L, name);
	while (lua_gettop(L))
	{
		const char* top = lua_tostring(L, -1);
		Engine->Device->getLogger()->log("Lua stack: ", top, ELL_INFORMATION);
		lua_pop(L, 1);
	}
}

CLuaContext::CLuaContext(const c8* filename)
{
	L = lua_open();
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
}

}
