// Included before every file of the game (CMakeLists.txt): functions of the original's library that give other last digits than those of today.
// Read from the machine code of the German program (0x857750, 0x858b94, 0x858750).
#ifndef ORIGINAL_MATH_H
#define ORIGINAL_MATH_H

#include <math.h>

// The library calculates with the precision that Direct3D sets, so each step but the last is rounded to a float.
inline double OriginalRoot(double x)
{
	return (double) (float) sqrt((double) (float) ((double) (float) (1.0 + x) * (double) (float) (1.0 - x)));
}
inline double OriginalAsin(double x) { return atan2(x, OriginalRoot(x)); }
inline double OriginalAcos(double x) { return atan2(OriginalRoot(x), x); }
// 0 and not -0 for a y of -0.
inline double OriginalAtan2(double y, double x) { return y == 0.0 && x > 0.0 ? 0.0 : atan2(y, x); }

#define asin(x) OriginalAsin(x)
#define acos(x) OriginalAcos(x)
#define atan2(y, x) OriginalAtan2(y, x)

#endif
