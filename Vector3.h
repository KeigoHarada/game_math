//
// Created by 原田啓吾 on 2025/09/13.
//
#ifndef GAME_MATH_VECTOR3_H
#define GAME_MATH_VECTOR3_H
#include <cmath>

class Vector3 {
public:
  float x, y, z;

  Vector3() = default;

  Vector3(const Vector3& a) : x(a.x), y(a.y), z(a.z) {
  }

  Vector3(const float nx, const float ny,
          const float nz) : x(nx), y(ny), z(nz) {
  }

  Vector3& operator=(const Vector3& a) = default;

  Vector3& operator+=(const Vector3& a) {
    x += a.x;
    y += a.y;
    z += a.z;
    return *this;
  }

  bool operator==(const Vector3& a) const {
    return x == a.x && y == a.y && z == a.z;
  }

  bool operator!=(const Vector3& a) const {
    return x != a.x || y != a.y || z != a.z;
  }

  void zero() {
    x = 0;
    y = 0;
    z = 0;
  }

  Vector3 operator-() const {
    return Vector3(-x, -y, -z);
  }

  Vector3 operator+(const Vector3& a) const {
    return Vector3(x + a.x, y + a.y, z + a.z);
  }

  Vector3 operator-(const Vector3& a) const {
    return Vector3(x - a.x, y - a.y, z - a.z);
  }

  Vector3 operator*(const float a) const {
    return Vector3(x * a, y * a, z * a);
  }

  Vector3 operator/(const float a) const {
    const float oneOverA = 1.0f / a;
    return Vector3(x * oneOverA, y * oneOverA, z * oneOverA);
  }

  Vector3& operator+=(const Vector3 a) {
    x += a.x;
    y += a.y;
    z += a.z;
    return *this;
  }

  Vector3& operator-=(const Vector3 a) {
    x -= a.x;
    y -= a.y;
    z -= a.z;
    return *this;
  }

  Vector3& operator*=(const float a) {
    x *= a;
    y *= a;
    z *= a;
    return *this;
  }

  Vector3& operator/=(const float a) {
    const float oneOverA = 1.0f / a;
    x *= oneOverA;
    y *= oneOverA;
    z *= oneOverA;
    return *this;
  }

  // 正規化
  void normalize() {
    if (const float magSq = x * x + y * y + z * z; magSq > 0.0f) {
      const float oneOverSq = 1.0f / sqrtf(magSq);
      x *= oneOverSq;
      y *= oneOverSq;
      z *= oneOverSq;
    }
  }

  // 内積
  float operator *(const Vector3& a) const {
    return x * a.x + y * a.y + z * a.z;
  }
};

// 非メンバー関数

// vectorの大きさ
inline float vectorMag(const Vector3& a) {
  return sqrt(a.x * a.x + a.y * a.y + a.z * a.z);
}

// ベクトルの外積
inline Vector3 crossProduct(const Vector3& a, const Vector3& b) {
  return Vector3(a.y * b.z - a.z * b.y,
                 a.z * b.x - a.x * b.z,
                 a.x * b.y - a.y * b.x);
}

inline Vector3 operator*(float k, const Vector3& v) {
  return Vector3(v.x * k, v.y * k, v.z * k);
}

inline float distance(const Vector3& a, const Vector3& b) {
  const float dx = a.x - b.x;
  const float dy = a.y - b.y;
  const float dz = a.z - b.z;
  return sqrtf(dx * dx + dy * dy + dz * dz);
}

// global var
extern const Vector3 kZeroVector;

#endif //GAME_MATH_VECTOR3_H
