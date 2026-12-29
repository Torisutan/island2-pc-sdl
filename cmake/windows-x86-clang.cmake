# Builds 32-bit Windows programs on Linux with Clang, LLD and the headers and import libraries of Wine.
set(CMAKE_SYSTEM_NAME Windows)
set(CMAKE_SYSTEM_PROCESSOR x86)
set(ISLAND2_WINE_LIBRARIES /usr/lib/wine/i386-windows CACHE PATH "Wine's import libraries for 32-bit Windows")
set(ISLAND2_WINE_HEADERS /usr/include/wine CACHE PATH "Wine's headers")
list(APPEND CMAKE_TRY_COMPILE_PLATFORM_VARIABLES ISLAND2_WINE_LIBRARIES ISLAND2_WINE_HEADERS)

set(CMAKE_CXX_COMPILER clang++)
set(CMAKE_CXX_COMPILER_TARGET i686-w64-windows-gnu)
set(CMAKE_AR llvm-ar CACHE FILEPATH "")
set(CMAKE_RANLIB llvm-ranlib CACHE FILEPATH "")
# There is no MinGW here whose start files and libraries could be used.
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

execute_process(COMMAND clang -print-resource-dir OUTPUT_VARIABLE resources OUTPUT_STRIP_TRAILING_WHITESPACE)
set(CMAKE_CXX_FLAGS_INIT "-nostdinc -isystem ${resources}/include -isystem ${ISLAND2_WINE_HEADERS}/msvcrt -isystem ${ISLAND2_WINE_HEADERS}/windows -isystem ${CMAKE_CURRENT_LIST_DIR}/wine")
set(CMAKE_EXE_LINKER_FLAGS_INIT "-fuse-ld=lld -nostdlib -L${ISLAND2_WINE_LIBRARIES}")
set(CMAKE_SHARED_LINKER_FLAGS_INIT "-fuse-ld=lld -nostdlib -L${ISLAND2_WINE_LIBRARIES}")
set(CMAKE_CXX_STANDARD_LIBRARIES "" CACHE STRING "")
