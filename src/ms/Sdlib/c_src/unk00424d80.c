// No assert names this file.
#include <math.h>

#include "unk00424d80.h"

#define HALF_PI 1.5707964f

// FUNCTION: ISLAND2 0x00424d80
void FUN_00424d80(struct sUnk00424d80* a, struct sUnk00424d80* b, struct sUnk00424d80* c)
{
	a->unk0x00 = b->unk0x00 + c->unk0x00;
	a->unk0x04 = b->unk0x04 + c->unk0x04;
	a->unk0x08 = b->unk0x08 + c->unk0x08;
	a->unk0x0c = b->unk0x0c + c->unk0x0c;
}

// FUNCTION: ISLAND2 0x00424dca
void FUN_00424dca(struct sUnk00424d80* a, struct sUnk00424d80* b, struct sUnk00424d80* c)
{
	a->unk0x00 = b->unk0x00 - c->unk0x00;
	a->unk0x04 = b->unk0x04 - c->unk0x04;
	a->unk0x08 = b->unk0x08 - c->unk0x08;
	a->unk0x0c = b->unk0x0c - c->unk0x0c;
}

// FUNCTION: ISLAND2 0x00424e14
void FUN_00424e14(struct sUnk00424d80* a, struct sUnk00424d80* b, struct sUnk00424d80* c)
{
	a->unk0x00 = b->unk0x00 * c->unk0x0c + b->unk0x04 * c->unk0x08 - b->unk0x08 * c->unk0x04 + b->unk0x0c * c->unk0x00;
	a->unk0x04 = -b->unk0x00 * c->unk0x08 + b->unk0x04 * c->unk0x0c + b->unk0x08 * c->unk0x00 + b->unk0x0c * c->unk0x04;
	a->unk0x08 = b->unk0x00 * c->unk0x04 - b->unk0x04 * c->unk0x00 + b->unk0x08 * c->unk0x0c + b->unk0x0c * c->unk0x08;
	a->unk0x0c = -b->unk0x00 * c->unk0x00 - b->unk0x04 * c->unk0x04 - b->unk0x08 * c->unk0x08 + b->unk0x0c * c->unk0x0c;
}

// FUNCTION: ISLAND2 0x00424f04
void FUN_00424f04(struct sUnk00424d80* a)
{
	float norm = a->unk0x0c * a->unk0x0c + a->unk0x00 * a->unk0x00 + a->unk0x04 * a->unk0x04 + a->unk0x08 * a->unk0x08;
	float scale;

	if (norm > 0.0) {
		scale = 1.0 / norm;
		a->unk0x0c = a->unk0x0c * scale;
		a->unk0x00 = -a->unk0x00 * scale;
		a->unk0x04 = -a->unk0x04 * scale;
		a->unk0x08 = -a->unk0x08 * scale;
	}
	else {
		a->unk0x0c = 1.0f;
		a->unk0x00 = 0.0f;
		a->unk0x04 = 0.0f;
		a->unk0x08 = 0.0f;
	}
}

// FUNCTION: ISLAND2 0x00424fca
void FUN_00424fca(struct sUnk00424d80* a)
{
	float norm = a->unk0x0c * a->unk0x0c + a->unk0x00 * a->unk0x00 + a->unk0x04 * a->unk0x04 + a->unk0x08 * a->unk0x08;
	float scale;

	if (norm > 0.0) {
		norm = sqrt(norm);
		scale = 1.0 / norm;
		a->unk0x0c *= scale;
		a->unk0x00 *= scale;
		a->unk0x04 *= scale;
		a->unk0x08 *= scale;
	}
	else {
		a->unk0x0c = 1.0f;
		a->unk0x00 = 0.0f;
		a->unk0x04 = 0.0f;
		a->unk0x08 = 0.0f;
	}
}

// FUNCTION: ISLAND2 0x0042509b
void FUN_0042509b(struct sUnk00424d80* a, float b, float c, float d)
{
	float cr = cos(b / 2.0);
	float cp = cos(-c / 2.0);
	float cy = cos(d / 2.0);
	float sr = sin(b / 2.0);
	float sp = sin(-c / 2.0);
	float sy = sin(d / 2.0);
	float cpcy = cp * cy;
	float spsy = sp * sy;

	a->unk0x0c = cr * cpcy + sr * spsy;
	a->unk0x00 = sr * cpcy - cr * spsy;
	a->unk0x04 = cr * sp * cy + sr * cp * sy;
	a->unk0x08 = cr * cp * sy - sr * sp * cy;
}

// FUNCTION: ISLAND2 0x004251b2
void FUN_004251b2(struct sUnk00424d80* a, struct Matrix4* b)
{
	int nxt[3] = {1, 2, 0};
	float tr;
	float s;
	float q[4];
	int i;
	int j;
	int k;

	tr = b->m[0][0] + b->m[1][1] + b->m[2][2];
	if (tr > 0.0) {
		s = sqrt((float) (tr + 1.0));
		a->unk0x0c = s / 2.0;
		s = 0.5f / s;
		a->unk0x00 = (b->m[2][1] - b->m[1][2]) * s;
		a->unk0x04 = (b->m[0][2] - b->m[2][0]) * s;
		a->unk0x08 = (b->m[1][0] - b->m[0][1]) * s;
	}
	else {
		i = 0;
		if (b->m[1][1] > b->m[0][0])
			i = 1;
		if (b->m[2][2] > b->m[i][i])
			i = 2;
		j = nxt[i];
		k = nxt[j];
		s = sqrt((float) ((b->m[i][i] - (b->m[j][j] + b->m[k][k])) + 1.0));
		q[i] = s * 0.5;
		if (s != 0.0)
			s = 0.5 / s;
		q[3] = (b->m[k][j] - b->m[j][k]) * s;
		q[j] = (b->m[j][i] + b->m[i][j]) * s;
		q[k] = (b->m[k][i] + b->m[i][k]) * s;
		a->unk0x00 = q[0];
		a->unk0x04 = q[1];
		a->unk0x08 = q[2];
		a->unk0x0c = q[3];
	}
}

// FUNCTION: ISLAND2 0x004253dd
void FUN_004253dd(struct Matrix4* a, struct sUnk00424d80* b)
{
	float wx, wy, wz, xx, yy, yz, xy, xz, zz, x2, y2, z2;

	x2 = b->unk0x00 + b->unk0x00;
	y2 = b->unk0x04 + b->unk0x04;
	z2 = b->unk0x08 + b->unk0x08;
	xx = b->unk0x00 * x2;
	yy = b->unk0x04 * y2;
	zz = b->unk0x08 * z2;
	xy = b->unk0x00 * y2;
	xz = b->unk0x00 * z2;
	yz = b->unk0x04 * z2;
	wx = b->unk0x0c * x2;
	wy = b->unk0x0c * y2;
	wz = b->unk0x0c * z2;
	a->m[0][0] = 1.0f - (yy + zz);
	a->m[1][0] = xy + wz;
	a->m[2][0] = xz - wy;
	a->x = 0.0f;
	a->m[0][1] = xy - wz;
	a->m[1][1] = 1.0f - (xx + zz);
	a->m[2][1] = yz + wx;
	a->y = 0.0f;
	a->m[0][2] = xz + wy;
	a->m[1][2] = yz - wx;
	a->m[2][2] = 1.0f - (xx + yy);
	a->z = 0.0f;
	a->m[0][3] = 0.0f;
	a->m[1][3] = 0.0f;
	a->m[2][3] = 0.0f;
	a->w = 1.0f;
}

// FUNCTION: ISLAND2 0x0042553e
void FUN_0042553e(struct sUnk00424d80* a, struct sUnk00424d80* b, struct sUnk00424d80* c, float d)
{
	double cosom = b->unk0x00 * c->unk0x00 + b->unk0x04 * c->unk0x04 + b->unk0x08 * c->unk0x08 + b->unk0x0c * c->unk0x0c;
	struct sUnk00424d80 neg;
	struct sUnk00424d80* pTo;
	double omega;
	double sinom;
	double scale0;
	double scale1;

	if (cosom < 0.0) {
		cosom = -cosom;
		neg.unk0x00 = -c->unk0x00;
		neg.unk0x04 = -c->unk0x04;
		neg.unk0x08 = -c->unk0x08;
		neg.unk0x0c = -c->unk0x0c;
		pTo = &neg;
	}
	else
		pTo = c;
	if ((float) (1.0 + cosom) > 0.00001) {
		if ((float) (1.0 - cosom) > 0.00001) {
			float time = d;

			omega = acos(cosom);
			sinom = sin(omega);
			scale0 = (float) (sin((float) ((float) (1.0 - d) * omega)) / sinom);
			scale1 = (float) (sin((float) (d * omega)) / sinom);
		}
		else {
			scale0 = (float) (1.0 - d);
			scale1 = d;
		}
		a->unk0x00 = (float) (b->unk0x00 * scale0) + (float) (pTo->unk0x00 * scale1);
		a->unk0x04 = (float) (b->unk0x04 * scale0) + (float) (pTo->unk0x04 * scale1);
		a->unk0x08 = (float) (b->unk0x08 * scale0) + (float) (pTo->unk0x08 * scale1);
		a->unk0x0c = (float) (b->unk0x0c * scale0) + (float) (pTo->unk0x0c * scale1);
	}
	else {
		a->unk0x00 = -pTo->unk0x04;
		a->unk0x04 = pTo->unk0x00;
		a->unk0x08 = -pTo->unk0x0c;
		a->unk0x0c = pTo->unk0x08;
		scale0 = sin((float) ((float) (1.0 - d) * HALF_PI));
		scale1 = sin(d * HALF_PI);
		a->unk0x00 = (float) (b->unk0x00 * scale0) + (float) (a->unk0x00 * scale1);
		a->unk0x04 = (float) (b->unk0x04 * scale0) + (float) (a->unk0x04 * scale1);
		a->unk0x08 = (float) (b->unk0x08 * scale0) + (float) (a->unk0x08 * scale1);
		a->unk0x0c = (float) (b->unk0x0c * scale0) + (float) (a->unk0x0c * scale1);
	}
}

// FUNCTION: ISLAND2 0x004257b5
void FUN_004257b5(struct sUnk00424d80* a, struct sUnk00424d80* b, struct sUnk00424d80* c, float d, int e)
{
	int i;

	for (i = 0; i < e; i++) {
		FUN_0042553e(a, b, c, d);
		a++;
		b++;
		c++;
	}
}
