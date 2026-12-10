#pragma once
#include "string"
#include "filesystem"


template<typename T>
T resolveSymbol(LibraryHandle handle, const char* name)
{
    return reinterpret_cast<T>(getSymbol(handle, name));
}

LibraryHandle loadLibrary(const std::filesystem::path& path);

void* getSymbol(LibraryHandle handle, const char* name);

void unloadLibrary(LibraryHandle handle);