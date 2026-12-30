# SDL 3 as the target SDL3::SDL3, and SDL3_LIBRARY_FILE, the library that has to be beside the program (Windows).
if(WIN32)
    # The release for MinGW; its import library works with Clang and LLD too.
    include(FetchContent)
    FetchContent_Declare(sdl3 URL https://github.com/libsdl-org/SDL/releases/download/release-3.4.22/SDL3-devel-3.4.22-mingw.tar.gz
        URL_HASH SHA256=ae41d22d9ce52214e9d691415caaa1205d9e3eedd0a903a87b0202dba73975c0)
    FetchContent_MakeAvailable(sdl3)
    if(CMAKE_SIZEOF_VOID_P EQUAL 4)
        set(sdl3_folder ${sdl3_SOURCE_DIR}/i686-w64-mingw32)
    else()
        set(sdl3_folder ${sdl3_SOURCE_DIR}/x86_64-w64-mingw32)
    endif()
    set(SDL3_LIBRARY_FILE ${sdl3_folder}/bin/SDL3.dll)
    add_library(SDL3::SDL3 SHARED IMPORTED)
    set_target_properties(SDL3::SDL3 PROPERTIES IMPORTED_LOCATION ${SDL3_LIBRARY_FILE} IMPORTED_IMPLIB ${sdl3_folder}/lib/libSDL3.dll.a
        INTERFACE_INCLUDE_DIRECTORIES ${sdl3_folder}/include)
else()
    find_package(SDL3 CONFIG REQUIRED)
endif()
