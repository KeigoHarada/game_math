//
// Created by 原田啓吾 on 2025/09/17.
//

#ifndef GAME_MATH_EULERANGLES_H
#define GAME_MATH_EULERANGLES_H
#include "EulerAngles.h"

class Quaternion;
class Matrix4x3;
class RotationMatrix;

class EulerAngles {
public:
  float heading;
  float pitch;
  float bank;

  EulerAngles();

  EulerAngles(float h, float p, float b) : heading(h), pitch(p), bank(b) {
  }

  // 恒等化する
  void identify() { pitch = heading = bank = 0.0f; }

  // 正準オイラー角を決定する
  void canonize();

  // 四元数からオイラー角へ変換する
  void fromObjectToInertialQuaternion(const Quaternion& q);

  void fromInertialToObjectQuaternion(const Quaternion& q);

  // 座標変換行列をオイラー角形式に変換する
  void fromObjectToWorldMatrix(const Matrix4x3& m);

  void fromWorldToObjectMatrix(const Matrix4x3& m);

  //回転行列をオイラー角形式に変換する
  void fromRotationMatrix(const RotationMatrix& m);
};

extern const EulerAngles kEulerAnglesIdentity;

#endif //GAME_MATH_EULERANGLES_H