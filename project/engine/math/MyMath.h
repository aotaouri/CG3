#pragma once
#include "Matrix4x4.h"
#include "Vector3.h"

Matrix4x4 MakeAffineMatrix(const Vector3& scale, const Vector3& rotate, const Vector3& translate);
Matrix4x4 Inverse(const Matrix4x4& m);
Matrix4x4 MakeRotateXYZMatrix(const Vector3& rotate);
Matrix4x4 MakeTranslateMatrix(const Vector3& translate);
Matrix4x4 Multiply(const Matrix4x4& m1, const Matrix4x4& m2);
Vector3 TransformNormal(const Vector3& v, const Matrix4x4& m);
Matrix4x4 MakeIdentityMatrix();
Matrix4x4 MakeRotateXMatrix(float radian);
Matrix4x4 MakeRotateYMatrix(float radian);

Matrix4x4 MakeIdentity4x4();

struct Vector2
{
    float x, y;
};

inline Vector2& operator+=(Vector2& a, const Vector2& b)
{
	a.x += b.x;
	a.y += b.y;
	return a;
}

inline Vector3 operator*(const Vector3& v, float s)
{
    return { v.x * s, v.y * s, v.z * s };
}

inline Vector3 operator*(float s, const Vector3& v)
{
    return { v.x * s, v.y * s, v.z * s };
}

inline Vector3& operator+=(Vector3& a, const Vector3& b)
{
    a.x += b.x;
    a.y += b.y;
    a.z += b.z;
    return a;
}
struct Vector4
{
    float x, y, z, w;
};

namespace {
	// 平行投影行列(main.cppのものと同じ。MyMathに移したらこちらは削除)
	Matrix4x4 OrthographicMatrix(float left, float right, float bottom, float top, float nearClip, float farClip)
	{
		Matrix4x4 result = {};
		result.m[0][0] = 2.0f / (right - left);
		result.m[1][1] = 2.0f / (top - bottom);
		result.m[2][2] = 1.0f / (farClip - nearClip);
		result.m[3][0] = -(right + left) / (right - left);
		result.m[3][1] = -(top + bottom) / (top - bottom);
		result.m[3][2] = -nearClip / (farClip - nearClip);
		result.m[3][3] = 1.0f;
		return result;
	}
}

// Transform(スケール、回転、平行移動)
struct Transform
{
	Vector3 scale;
	Vector3 rotate;
	Vector3 translate;
};

// 透視投影行列
Matrix4x4 MakePerspectiveFovMatrix(float fovY, float aspectRatio, float nearClip, float farClip);

// 転置行列
Matrix4x4 Transpose(const Matrix4x4& m);