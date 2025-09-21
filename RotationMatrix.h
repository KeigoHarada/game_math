//
// Created by 原田啓吾 on 2025/09/20.
//

#ifndef GAME_MATH_ROTATIONMATRIX_H
#define GAME_MATH_ROTATIONMATRIX_H
class Vector3;
class EulerAngles;
class Quaternion;


class RotationMatrix {
public:
  float m11, m12, m13;
  float m21, m22, m23;
  float m31, m32, m33;

  void identity();

  void setup(const EulerAngles& orientation);

  // 四元数から回転行列生成
  void fromInertialToObjectQuaternion(const Quaternion& q);

  void fromObjectToInertialQuaternion(const Quaternion& q);

  // 回転する
  Vector3 inertialToObject(const Vector3& v) const;

  Vector3 objectToInertial(const Vector3& v) const;
};


#endif //GAME_MATH_ROTATIONMATRIX_H