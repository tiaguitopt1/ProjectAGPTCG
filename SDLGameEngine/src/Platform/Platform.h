#pragma once

#ifdef _WIN32
#include <windows.h>
#endif

namespace SDLGameEngine {
    namespace Platform {

        inline bool setWorkingDirectory(const char* path) {
#ifdef _WIN32
            return SetCurrentDirectoryA(path) != 0;
#else
            return false;
#endif
        }

    }
}