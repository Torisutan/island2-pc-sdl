// What is inline assembly in the original, as C++. The names and parameters are those of the decompilation, so its files can still be merged.
//
// The original calculates this on the x87 FPU. Direct3D 7 sets that to 24 bits because the game never asks for DDSCL_FPUPRESERVE, so each
// step is rounded to a float, as it is here. The order of the additions is that of the assembly and must stay.
#ifndef ASSEMBLY_H
#define ASSEMBLY_H

#include <math.h>
#include <string.h>

// The products of a vector and the upper three rows of a matrix, plus three numbers. Everything is read before anything is written: "to" may be "from".
inline void MultiplyAndAdd(float* to, const float* matrix, const float* from, float x, float y, float z)
{
	float resultX = from[0] * matrix[0] + from[1] * matrix[4] + from[2] * matrix[8] + x;
	float resultY = from[0] * matrix[1] + from[1] * matrix[5] + from[2] * matrix[9] + y;
	float resultZ = from[0] * matrix[2] + from[1] * matrix[6] + from[2] * matrix[10] + z;

	to[0] = resultX;
	to[1] = resultY;
	to[2] = resultZ;
}

inline void Multiply(float* to, const float* matrix, const float* from)
{
	float resultX = from[0] * matrix[0] + from[1] * matrix[4] + from[2] * matrix[8];
	float resultY = from[0] * matrix[1] + from[1] * matrix[5] + from[2] * matrix[9];
	float resultZ = from[0] * matrix[2] + from[1] * matrix[6] + from[2] * matrix[10];

	to[0] = resultX;
	to[1] = resultY;
	to[2] = resultZ;
}

// A point times a matrix. All three are pointers in variables.
#define TRANSFORM_POINT(to, matrix, from) \
	{ \
		const float* rows = (const float*) (matrix); \
		MultiplyAndAdd((float*) (to), rows, (const float*) (from), rows[12], rows[13], rows[14]); \
	}

// A direction times a matrix: without its position.
#define TRANSFORM_DIRECTION(to, matrix, from) Multiply((float*) (to), (const float*) (matrix), (const float*) (from));

// Three floats times a scale, rounded to the nearest integers, and to the even one in the middle.
#define SCALE_COLOR(scale, r, g, b, ir, ig, ib) \
	{ \
		ir = (int) lrintf((r) * (scale)); \
		ig = (int) lrintf((g) * (scale)); \
		ib = (int) lrintf((b) * (scale)); \
	}

// The same with two colours.
#define SCALE_COLOR_AND_HIGHLIGHT(scale, r, g, b, ir, ig, ib, r2, g2, b2, ir2, ig2, ib2) \
	SCALE_COLOR(scale, r, g, b, ir, ig, ib) \
	SCALE_COLOR(scale, r2, g2, b2, ir2, ig2, ib2)

// A number of four bytes, float or not, from a place in a vertex, and back.
#define READ_NUMBER(value, vertex, offset) memcpy(&(value), (const char*) (vertex) + (offset), 4);
#define WRITE_NUMBER(vertex, offset, value) memcpy((char*) (vertex) + (offset), &(value), 4);

#endif
