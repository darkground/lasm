#pragma once

#pragma region BUILD_OPTIONS

 // Interpreter major version. Indicates language support level.
#define MAJOR_VERSION 3
// Interpreter minor version. Indicates feature set support level.
#define MINOR_VERSION 8
// Interpreter patch version. Indicates bug fix support level.
#define PATCH_VERSION 3

/*
 * Interpreter Cell type.
 * This cell type is used in memory and registers.
 */
using cell_t = int;

//#define PROFILER "profiler"
#define DEBUGGER "debugger"

#pragma endregion BUILD_OPTIONS

#define STRINGIFY(x) #x
#define TOSTRING(x) STRINGIFY(x)

#ifdef _WIN32
#define BUILD_PLATFORM "win32"
#elif __unix__
#define BUILD_PLATFORM "unix"
#elif __linux__
#define BUILD_PLATFORM "linux"
#elif __APPLE__
#define BUILD_PLATFORM "macOS"
#else
#define BUILD_PLATFORM "unknown"
#endif

// Interpreter version.
#define BUILD_STRING TOSTRING(MAJOR_VERSION) "." TOSTRING(MINOR_VERSION) "." TOSTRING(PATCH_VERSION)
// Interpreter build info.
#define BUILD_INFO BUILD_STRING " (" BUILD_PLATFORM ", " __DATE__ ", " __TIME__ ")"
