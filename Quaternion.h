//
// Created by 原田啓吾 on 2025/09/18.
//

#ifndef GAME_MATH_QUATERNION_H
#define GAME_MATH_QUATERNION_H
#include "EulerAngles.h"
class Vector3;
class EulerAngles;

class Quaternion {
public:
  float x, y, z, w;

  // 恒等四元数にする
  void identity();

  void setToRotateAboutX(float theta);

  void setToRotateAboutY(float theta);

  void setToRotateAboutZ(float theta);

  void setToRotateAboutAxis(const Vector3& axis, float theta);

  // object <-> internal 空間の回転を実行
  void setToRotateObjectToInternal(const EulerAngles& orientation);

  void setToRotateObjectToObject(const EulerAngles& orientation);

  // 外積
  Quaternion operator*(const Quaternion& q) const;

  Quaternion& operator*=(const Quaternion& q);

  void normalize();

  float getRotationAngle() const;

  Vector3 getRotationAxis() const;
};

extern const Quaternion kQuaternionIdentity;

extern float dotProduct(const Quaternion& q1, const Quaternion& q2);

extern Quaternion slerp(const Quaternion& q1, const Quaternion& q2, float t);

extern Quaternion conjugate(const Quaternion& q);

extern Quaternion pow(const Quaternion& q, float exponent);
#endif //GAME_MATH_QUATERNION_H