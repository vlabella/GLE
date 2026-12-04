#include <cstdio>

#include "iapi.h"

#ifdef _WIN32

#include <windows.h>

#else

#include <dlfcn.h>

#endif

int main()
{
#ifdef _WIN32

#if defined(_WIN64)
    const char* libraryName = "gsdll64.dll";
#else
    const char* libraryName = "gsdll32.dll";
#endif

    HMODULE library = LoadLibraryA(libraryName);
    if (library == nullptr) {
        return 1;
    }

    PFN_gsapi_revision gsapi_revision =
        reinterpret_cast<PFN_gsapi_revision>(
            GetProcAddress(library, "gsapi_revision")
        );

    if (gsapi_revision == nullptr) {
        FreeLibrary(library);
        return 2;
    }

#else

#ifdef __APPLE__
    const char* libraryName = "libgs.dylib";
#else
    const char* libraryName = "libgs.so";
#endif

    void* library = dlopen(libraryName, RTLD_NOW);
    if (library == nullptr) {
        return 1;
    }

    PFN_gsapi_revision gsapi_revision =
        reinterpret_cast<PFN_gsapi_revision>(
            dlsym(library, "gsapi_revision")
        );

    if (gsapi_revision == nullptr) {
        dlclose(library);
        return 2;
    }

#endif

    gsapi_revision_t revision{};

    if (gsapi_revision(&revision, sizeof(revision)) != 0) {
#ifdef _WIN32
        FreeLibrary(library);
#else
        dlclose(library);
#endif
        return 3;
    }

    std::printf("%ld\n", revision.revision);

#ifdef _WIN32
    FreeLibrary(library);
#else
    dlclose(library);
#endif

    return 0;
}