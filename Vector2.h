#pragma once

class Vector2
{
public:
	float x;
	float y;

	Vector2(float X = 0, float Y = 0);

	float Length();
	Vector2 Normalize();
	Vector2 operator+(const Vector2& v);
	void operator+=(const Vector2& v);
	Vector2 operator-(const Vector2& v);
	Vector2 operator-();
	void operator-=(const Vector2& v);
	Vector2 operator*(float f);
	void operator*=(float f);
	float operator*(const Vector2& v);
	Vector2 operator/(float f);
	void operator/=(float f);
};

inline Vector2 operator*(float f, const Vector2& v)
{
	return Vector2(v.x * f, v.y * f);
}