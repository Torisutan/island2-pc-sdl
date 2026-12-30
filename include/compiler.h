#ifndef COMPILER_H
#define COMPILER_H

// What each compiler calls differently.

// A case that goes on into the next one, as in the original.
#if defined(__GNUC__)
#define FALLTHROUGH __attribute__((fallthrough))
#else
#define FALLTHROUGH ((void) 0)
#endif

// For functions of the original that divide by zero and go on with the infinite result, as the FPU gives it. The sanitizer would report them.
#if defined(__clang__)
#define DIVIDES_BY_ZERO __attribute__((no_sanitize("float-divide-by-zero")))
#else
#define DIVIDES_BY_ZERO
#endif

// A function whose parameter number text is a format for those from number first on, as with printf.
#if defined(__GNUC__)
#define LIKE_PRINTF(text, first) __attribute__((format(printf, text, first)))
#else
#define LIKE_PRINTF(text, first)
#endif

// Structs without a name inside of others: not in the standard, but every compiler has them.
#if defined(__GNUC__)
#define UNNAMED __extension__
#else
#define UNNAMED
#endif

#endif
