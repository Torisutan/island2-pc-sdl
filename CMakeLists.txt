cmake_minimum_required(VERSION 3.24)
project(island2 CXX)
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# The 32-bit Windows program is the reference: it uses the original's DirectX and Miles. All others have parts of our own instead.
if(WIN32 AND CMAKE_SIZEOF_VOID_P EQUAL 4)
    set(directx ON)
else()
    set(directx OFF)
endif()

include(cmake/Sources.cmake)
include(cmake/SDL3.cmake)
include(cmake/Strict.cmake)

set(platform_sources src/platform/FileLayout.cpp src/platform/Random.cpp src/platform/Restored.cpp src/platform/TestMode.cpp src/platform/sdl/File.cpp src/platform/sdl/Folder.cpp src/platform/sdl/Input.cpp
    src/platform/sdl/Time.cpp src/platform/sdl/Window.cpp)
if(directx)
    list(APPEND platform_sources src/platform/windows/CrashLog.cpp src/platform/windows/Messages.cpp src/platform/windows/Runtime.cpp
        src/platform/windows/Start.cpp)
else()
    # sound is for Miles and DirectMusic, movie for DirectShow.
    list(REMOVE_ITEM ISLAND2_SOURCES src/ms/DX8Movie/c_src/MSFMV.cpp)
    if(WIN32)
        enable_language(RC)
        list(APPEND platform_sources src/platform/windows64/Runtime.cpp)
        set(icon src/platform/windows64/island2.rc)
    else()
        list(APPEND platform_sources src/platform/linux/CrashLog.cpp src/platform/linux/Runtime.cpp)
    endif()
    list(APPEND platform_sources src/platform/direct3d/Direct3D.cpp src/platform/direct3d/Frames.cpp
        src/platform/gl/Renderer.cpp src/platform/movie/Movie.cpp src/platform/null/Renderer.cpp
        src/platform/Renderer.cpp src/platform/sound/DirectMusic.cpp src/platform/sound/Miles.cpp src/platform/sound/Performer.cpp
        src/platform/sound/Sequence.cpp src/platform/sound/Synth.cpp src/platform/sound/Voice.cpp src/platform/vulkan/Renderer.cpp)

    # The compiled shaders for Vulkan are in the repository, so that building needs no Vulkan SDK. Do they belong to the text?
    set(shader_text "")
    foreach(name draw.frag draw.vert state.glsl)
        file(READ src/platform/vulkan/${name} text)
        string(APPEND shader_text "${text}")
        set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS src/platform/vulkan/${name})
    endforeach()
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS src/platform/vulkan/Shaders.h)
    string(REPLACE "\r\n" "\n" shader_text "${shader_text}")
    string(SHA256 shader_sum "${shader_text}")
    file(STRINGS src/platform/vulkan/Shaders.h shader_line REGEX "^// sum: ")
    if(NOT shader_line STREQUAL "// sum: ${shader_sum}")
        message(FATAL_ERROR "The shaders in src/platform/vulkan have changed. Start tools/shaders.py, which compiles them.")
    endif()
endif()

add_executable(island2 WIN32 ${ISLAND2_SOURCES} ${platform_sources} ${icon})
# The original compiles its .c files as C++ too.
set_source_files_properties(${ISLAND2_SOURCES} PROPERTIES LANGUAGE CXX)

# Several zones have headers of the same name; the sources include those by their path. The one exception is seabed.h, always that of SGGen, whose
# folder comes first in this order.
file(GLOB header_folders CONFIGURE_DEPENDS LIST_DIRECTORIES true src/*/*/c_hdrs)
list(SORT header_folders)
target_include_directories(island2 PRIVATE include src src/platform ${header_folders})

# -fasm-blocks and -fdeclspec: extensions of Visual C++ in the sources. 24-bit x87 arithmetic, which the original has, is float arithmetic with SSE;
# a * b + c must not become one operation.
if(MSVC)
    # Visual C++ has the same rules by itself, but for these: static variables of functions without a lock, and no second operator delete.
    target_compile_options(island2 PRIVATE "$<$<COMPILE_LANGUAGE:CXX>:/fp:precise;/GR-;/Zc:threadSafeInit-;/Zc:sizedDealloc-;/MP>")
    target_compile_definitions(island2 PRIVATE _HAS_EXCEPTIONS=0 _CRT_SECURE_NO_WARNINGS _CRT_NONSTDC_NO_WARNINGS)
else()
    target_compile_options(island2 PRIVATE -x c++ -msse2 -mfpmath=sse -ffp-contract=off -fsigned-char -fno-strict-aliasing
        -fno-delete-null-pointer-checks -fwrapv -fno-exceptions -fno-rtti $<$<CXX_COMPILER_ID:Clang>:-fdeclspec>)
endif()
island2_strict(island2 OWN ${platform_sources} DECOMPILED ${ISLAND2_SOURCES})

set(original_math ${CMAKE_CURRENT_SOURCE_DIR}/include/original_math.h)
if(NOT directx)
    # compat: what the game takes from the headers of Windows. Frame pointers: for TestModeRandom.
    target_include_directories(island2 BEFORE PRIVATE src/platform/compat)
    target_include_directories(island2 SYSTEM PRIVATE third_party third_party/khronos)
    set(visualc ${CMAKE_CURRENT_SOURCE_DIR}/src/platform/compat/visualc.h)
    if(MSVC)
        target_compile_options(island2 PRIVATE $<$<COMPILE_LANGUAGE:CXX>:/FI${visualc}> $<$<COMPILE_LANGUAGE:CXX>:/FI${original_math}>)
        # The only file with the real headers of Windows.
        add_library(windows64 OBJECT src/platform/windows64/CrashLog.cpp)
        island2_strict(windows64 OWN src/platform/windows64/CrashLog.cpp)
        target_include_directories(windows64 PRIVATE include)
        target_compile_definitions(windows64 PRIVATE _CRT_SECURE_NO_WARNINGS)
        target_link_libraries(island2 PRIVATE windows64 SDL3::SDL3)
        add_custom_command(TARGET island2 POST_BUILD COMMAND ${CMAKE_COMMAND} -E copy_if_different ${SDL3_LIBRARY_FILE} $<TARGET_FILE_DIR:island2> VERBATIM)
        return()
    endif()
    target_compile_options(island2 PRIVATE "SHELL:-include ${visualc}" "SHELL:-include ${original_math}" -fno-omit-frame-pointer)
    target_link_options(island2 PRIVATE -Wl,--wrap=malloc -Wl,--wrap=realloc -Wl,--wrap=rand -Wl,--wrap=srand)
    if(WIN32)
        # The only file with the real headers of Windows.
        add_library(windows64 OBJECT src/platform/windows64/CrashLog.cpp)
        island2_strict(windows64 OWN src/platform/windows64/CrashLog.cpp)
        target_include_directories(windows64 PRIVATE include)
        target_compile_options(windows64 PRIVATE -fno-exceptions -fno-rtti)
        # Without the C++ library: its math.h has functions for floats, and sin(x) with a float has to be the one for doubles.
        target_compile_options(island2 PRIVATE -nostdinc++ -fno-threadsafe-statics)
        target_link_options(island2 PRIVATE -nostdlib++ -static)
        target_link_libraries(island2 PRIVATE windows64 SDL3::SDL3)
        # The program needs it beside itself.
        add_custom_command(TARGET island2 POST_BUILD COMMAND ${CMAKE_COMMAND} -E copy_if_different ${SDL3_LIBRARY_FILE} $<TARGET_FILE_DIR:island2> VERBATIM)
        return()
    endif()

    option(ISLAND2_SANITIZE "Look for wrong uses of memory and undefined behaviour while the game runs" OFF)
    if(ISLAND2_SANITIZE)
        # All that "undefined" leaves out, too. -fwrapv would hide numbers that become too large. Whether a report ends the program is said when it
        # starts (tools/run.sh), so one run can also collect them all.
        set(sanitizers -fsanitize=address,undefined,float-divide-by-zero,float-cast-overflow,local-bounds,nullability)
        target_compile_options(island2 PRIVATE ${sanitizers} -fsanitize-recover=all -fno-sanitize-recover=local-bounds -fsanitize-address-use-after-scope
            -fsanitize-address-use-after-return=always -fno-wrapv)
        target_link_options(island2 PRIVATE ${sanitizers})
    endif()
    target_link_options(island2 PRIVATE -Wl,--version-script=${CMAKE_CURRENT_SOURCE_DIR}/cmake/linux.map)
    set_property(TARGET island2 APPEND PROPERTY LINK_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/cmake/linux.map)
    target_link_libraries(island2 PRIVATE SDL3::SDL3 m)
    return()
endif()

target_compile_definitions(island2 PRIVATE ISLAND2_DIRECTX)
target_compile_options(island2 PRIVATE "SHELL:-include ${original_math}")
# The Miles Sound System is a file of the game; only what is needed to link against it is made here.
set(mss32 ${CMAKE_CURRENT_BINARY_DIR}/libmss32.a)
add_custom_command(OUTPUT ${mss32} COMMAND llvm-dlltool -m i386 -d ${CMAKE_CURRENT_SOURCE_DIR}/cmake/mss32.def -l ${mss32}
    DEPENDS cmake/mss32.def VERBATIM)
add_custom_target(mss32_library DEPENDS ${mss32})
add_dependencies(island2 mss32_library)
set_property(TARGET island2 APPEND PROPERTY LINK_DEPENDS ${mss32})

# Always at the same address, as the original: then two runs can be compared, and crash logs read.
target_link_options(island2 PRIVATE -Wl,-e,_mainCRTStartup -Wl,--error-limit=0 -Wl,--image-base=0x400000 -Wl,--disable-dynamicbase
    -Wl,--wrap=malloc -Wl,--wrap=realloc -Wl,--wrap=rand -Wl,--wrap=srand)
target_link_libraries(island2 PRIVATE SDL3::SDL3 ${mss32} winecrt0 ddraw comctl32 ole32 gdi32 user32 ucrtbase kernel32 compiler-rt)

# The program needs it beside itself.
add_custom_command(TARGET island2 POST_BUILD COMMAND ${CMAKE_COMMAND} -E copy_if_different ${SDL3_LIBRARY_FILE} $<TARGET_FILE_DIR:island2> VERBATIM)

# For comparisons with the retail program, see docs/TESTING.md: cmake --build --preset windows-x86-clang --target probe
add_library(probe SHARED EXCLUDE_FROM_ALL src/probe/Probe.cpp src/platform/windows/Start.cpp)
set_target_properties(probe PROPERTIES OUTPUT_NAME dinput8 PREFIX "")
target_include_directories(probe PRIVATE include src ${header_folders})
target_compile_options(probe PRIVATE -fasm-blocks -fdeclspec -msse2 -fno-threadsafe-statics -fno-exceptions -fno-rtti -Wno-everything -Werror=return-type)
target_link_options(probe PRIVATE -Wl,-e,_DllMainCRTStartup@12 -Wl,--kill-at)
target_link_libraries(probe PRIVATE winecrt0 user32 ucrtbase kernel32 compiler-rt)
