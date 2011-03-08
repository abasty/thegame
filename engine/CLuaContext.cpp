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

int CLuaContext::doFile(const c8* filename)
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

	Engine->Device->getLogger()->log("Cannot open lua file", dest.c_str(), ELL_ERROR);
	return 0;
}

CLuaContext::CLuaContext()
{
	L = lua_open();
	if (!L)
		return;

	luaL_openlibs(L);
}

CLuaContext::~CLuaContext()
{
	lua_close(L);
}

}
