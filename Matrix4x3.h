//
// Created by 原田啓吾 on 2025/09/20.
//

#ifndef GAME_MATH_MATRIX4X3_H
#define GAME_MATH_MATRIX4X3_H
#include "Vector3.h"
class Vector3;
class EulerAngles;
class Quaternion;
class RotationMatrix;

class Matrix4x3 {
public:
  float m11, m12, m13;
  float m21, m22, m23;
  float m31, m32, m33;
  float tx, ty, tz;

  void identity();

  void zeroTranslation();

  void setTranslation(const Vector3& t);

  void setupTranslation(const Vector3& t);

  // 座標変換をする行列をセットアップ
  void setupLocalToParent(const Vector3& pos, const EulerAngles& orient);

  void setupLocalToParent(const Vector3& pos, const RotationMatrix& orient);

  void setupParentToLocal(const Vector3& pos, const EulerAngles& orient);

  void setupParentToLocal(const Vector3& pos, const RotationMatrix& orient);

  void setupRotate(int axis, float theta);

  void setupRotate(const Vector3& axis, float theta);

  void fromQuaternion(const Quaternion& q);

  void setupScale(const Vector3& s);

  void setupScaleAlongAxis(const Vector3& axis, float k);

  void setupShear(int axis, float s, float t);

  void setupProject(const Vector3& n);

  void setupReflect(int axis, float k = 0.0f);

  void setupReflect(const Vector3& n);
};

Vector3 operator*(const Vector3& v, const Matrix4x3& m);

Matrix4x3 operator*(const Matrix4x3& a, const Matrix4x3& b);

Vector3& operator*=(Vector3& v, const Matrix4x3& m);

Matrix4x3& operator*=(Matrix4x3& a, const Matrix4x3& b);

// 行列式
float determinant(const Matrix4x3& m);

Matrix4x3 inverse(const Matrix4x3& m);

Vector3 getTranslation(const Matrix4x3& m);

Vector3 getPositionFromParentToLocalMatrix(const Matrix4x3& m);

Vector3 getPositionFromLocalToParentMatrix(const Matrix4x3& m);

#endif //GAME_MATH_MATRIX4X3_H