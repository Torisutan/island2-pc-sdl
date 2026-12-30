// The vector and the 4x4 matrix that nearly every file uses. The exe does not name them; these names describe the layout.
#ifndef VECTOR_H
#define VECTOR_H

#include "compiler.h"

struct Vector3 {
	float x, y, z;
};

struct Matrix4 {
	union {
		float m[4][4];
		UNNAMED struct {
			float rows[3][4];
			union {
				UNNAMED struct {
					float x, y, z, w;
				};
				struct Vector3 position;
			}; // at 0x30
		};
	};
};

#endif
