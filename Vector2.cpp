#include "Vector2.h"
#include "math.h"
#include <windows.h>
Vector2::Vector2(float X, float Y)
{
	x = X;
	y = Y;
}

float Vector2::Length()
{
	return sqrt(x * x + y * y);
}

Vector2 Vector2::Normalize()
{
	float len = sqrt(x * x + y * y);
	if (len == 0)
		return Vector2();
	return Vector2(x / len, y / len);
}

Vector2 Vector2::operator+(const Vector2& v)
{
	return Vector2(x + v.x, y + v.y);
}

void Vector2::operator+=(const Vector2& v)
{
	x += v.x;
	y += v.y;
}

Vector2 Vector2::operator-(const Vector2& v)
{
	return Vector2(x - v.x, y - v.y);
}

Vector2 Vector2::operator-()
{
	return Vector2(-x, -y);
}

void Vector2::operator-=(const Vector2& v)
{
	x -= v.x;
	y -= v.y;
}

Vector2 Vector2::operator*(float f)
{
	return Vector2(x * f, y * f);
}

void Vector2::operator*=(float f)
{
	x *= f;
	y *= f;
}

float Vector2::operator*(const Vector2& v)
{
	return x * v.x + y * v.y;
}

Vector2 Vector2::operator/(float f)
{
	return Vector2(x / f, y / f);
}

void Vector2::operator/=(float f)
{
	x /= f;
	y /= f;
}
