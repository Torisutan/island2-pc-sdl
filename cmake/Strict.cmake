# The warnings that the sources have to compile without, as errors. There are two sets: all of them for our own code in src/platform, and fewer for
# the decompiled code, which should stay close to the original. docs/TESTING.md has the reasons for the exceptions.
option(ISLAND2_STRICT "Compile with strict warnings, as errors" ON)

function(island2_strict target)
    cmake_parse_arguments(PARSE_ARGV 1 of "" "" "OWN;DECOMPILED")
    if(NOT ISLAND2_STRICT)
        target_compile_options(${target} PRIVATE $<IF:$<CXX_COMPILER_ID:MSVC>,/w,-w>)
        return()
    endif()

    if(MSVC)
        # 4100: unused parameters. 4201: structs without a name.
        set(base /W4 /WX /permissive- /sdl /wd4201 /wd4100)
        # Those that /W4 leaves out. MSBuild puts them behind all /wd, so the decompiled code must not get the ones it goes without.
        set(more /w14062 /w14165 /w14287 /w14311 /w14545 /w14546 /w14547 /w14549 /w14555 /w14826 /w14905 /w14906 /w14928)
        set(all ${base} ${more} /w14242 /w14254 /w14263 /w14265 /w14296)
        # 4244, 4267, 4305, 4309, 4245, 4838, 4310: conversions. 4101, 4189: unused variables. 4127, 4702, 4706: constant conditions, code that is never
        # reached, and assignments in conditions.
        set(decompiled ${base} ${more} /wd4244 /wd4267 /wd4305 /wd4309 /wd4245 /wd4838 /wd4310 /wd4101 /wd4189 /wd4127 /wd4702 /wd4706)
    else()
        set(all -Wall -Wextra -Wpedantic -Werror -Wshadow -Wconversion -Wsign-conversion -Wcast-qual -Wcast-align -Wformat=2 -Wwrite-strings
            -Wnon-virtual-dtor -Woverloaded-virtual -Wdouble-promotion -Wnull-dereference -Wundef -Wmissing-declarations -Wimplicit-fallthrough -Wvla
            -Wredundant-decls -Wno-unused-parameter)
        # Conversions, alignment (the sanitizer looks at it), and what is unused or left out: the original is full of them, and they are no mistakes.
        set(exceptions -Wno-conversion -Wno-sign-conversion -Wno-double-promotion -Wno-cast-align -Wno-char-subscripts -Wno-missing-declarations
            -Wno-missing-field-initializers -Wno-unused-variable -Wno-unused-but-set-variable -Wno-unused-but-set-parameter -Wno-multichar
            -Wno-format-nonliteral -Wno-unused-result -Wno-non-virtual-dtor -Wdelete-non-virtual-dtor)
        if(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
            # "conditional" also reports variables that only look as if they were not set.
            list(APPEND all -Wsometimes-uninitialized -Wcomma -Wextra-semi -Wunreachable-code -Wunreachable-code-return -Wconditional-uninitialized
                -Wno-gnu-anonymous-struct -Wno-nested-anon-types -Wno-gnu-include-next)
            list(APPEND exceptions -Wno-unreachable-code -Wno-unreachable-code-return -Wno-conditional-uninitialized -Wno-four-char-constants -Wno-enum-float-conversion
                -Wno-implicit-int-float-conversion -Wno-implicit-const-int-float-conversion -Wno-format-zero-length)
            # Mistakes of the original, which stay. docs/BUGS.md lists them.
            list(APPEND exceptions -Wno-tautological-bitwise-compare -Wno-tautological-overlap-compare
                -Wno-tautological-constant-out-of-range-compare -Wno-memset-transposed-args)
            if(directx)
                # Structs of DirectX that have unions around each member.
                list(APPEND exceptions -Wno-missing-braces)
            endif()
        else()
            list(APPEND all -Wduplicated-cond -Wduplicated-branches -Wlogical-op)
            # The sizes of texts: every path starts with the short relative name of the folder _data, and the sanitizer looks at the rest.
            # The pointers to variables that are gone are set again before each use.
            list(APPEND exceptions -Wno-format-overflow -Wno-format-truncation -Wno-stringop-truncation -Wno-dangling-pointer)
            list(APPEND exceptions -Wno-duplicated-branches -Wno-duplicated-cond -Wno-logical-op -Wno-type-limits
                -Wno-memset-transposed-args -Wno-format-zero-length)
        endif()
        set(decompiled ${all} ${exceptions})
    endif()
    set_property(SOURCE ${of_OWN} APPEND PROPERTY COMPILE_OPTIONS ${all})
    if(of_DECOMPILED)
        set_property(SOURCE ${of_DECOMPILED} APPEND PROPERTY COMPILE_OPTIONS ${decompiled})
    endif()
endfunction()
