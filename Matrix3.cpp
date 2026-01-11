#include "Matrix3.h"
#include <math.h>
inline void Matrix3::identity()
{
   eM11 = 1.0f;
   eM12 = 0;
   eM21 = 0;
   eM22 = 1.0f;
   eDx = 0;
   eDy = 0;
}

inline void Matrix3::rotate(float r)
{
    eM11 = cos(r);  eM12 = sin(r);
    eM21 = -eM12;   eM22 = eM11;
    eDx = 0;        eDy = 0;
}

Matrix3::Matrix3()
{
    identity();
}

void Matrix3::Identity()
{
    identity();
}

void Matrix3::Translate(float x, float y)
{
    identity();
    eDx = x;
    eDy = y;
}

void Matrix3::Rotate_A(float a)
{
    rotate(a * 3.14 / 180);
}

void Matrix3::Rotate_R(float r)
{
    rotate(r);
}

void Matrix3::Scaling(float x, float y)
{
    identity();
    eM11 = x;
    eM22 = y;
}
/*                      m
        11 12  0        11 12 0
        21 22  0        21 22 0
        dx dy  1        dx dy 1
*/

Matrix3 Matrix3::operator*(const Matrix3& m)
{
    Matrix3 m2;

    m2.eM11 = eM11 * m.eM11 + eM12 * m.eM21;
    m2.eM12 = eM11 * m.eM12 + eM12 * m.eM22;

    m2.eM21 = eM21 * m.eM11 + eM22 * m.eM21;
    m2.eM22 = eM21 * m.eM12 + eM22 * m.eM22;

    m2.eDx = eDx * m.eM11 + eDy * m.eM21 + m.eDx;
    m2.eDy = eDx * m.eM12 + eDy * m.eM22 + m.eDy;

	return m2;
}

void Matrix3::operator*=(const Matrix3& m)
{
    Matrix3 m2;

    m2.eM11 = eM11 * m.eM11 + eM12 * m.eM21;
    m2.eM12 = eM11 * m.eM12 + eM12 * m.eM22;

    m2.eM21 = eM21 * m.eM11 + eM22 * m.eM21;
    m2.eM22 = eM21 * m.eM12 + eM22 * m.eM22;

    m2.eDx = eDx * m.eM11 + eDy * m.eM21 + m.eDx;
    m2.eDy = eDx * m.eM12 + eDy * m.eM22 + m.eDy;
    *this = m2;
}
