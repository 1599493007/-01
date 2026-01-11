#pragma once
#include "Vector2.h"
#include <windows.h>
class Matrix3 : public XFORM
{
	inline void identity();
	inline void rotate(float r);
public:
	Matrix3();
	void Identity();
	void Translate(float x, float y);
	void Rotate_A(float a);
	void Rotate_R(float r);
	void Scaling(float x, float y);
	Matrix3 operator *(const Matrix3& m);
	void operator *=(const Matrix3& m);
};

inline Vector2 operator*(const Vector2& v, const Matrix3& m)
{
	Vector2 v2;
	v2.x = v.x * m.eM11 + v.y * m.eM21 + m.eDx;
	v2.y = v.x * m.eM12 + v.y * m.eM22 + m.eDy;
	return v2;
}