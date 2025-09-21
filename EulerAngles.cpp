//
// Created by 原田啓吾 on 2025/09/17.
//
#include <math.h>
#include "EulerAngles.h"
#include "Quaternion.h"
#include "MathUtil.h"
#include "Matrix4x3.h"
#include "RotationMatrix.h"

const EulerAngles kEulerAnglesZero(0.0f, 0.0f, 0.0f);

void EulerAngles::canonize() {
  pitch = wrapPi(pitch);

  // pitchを正準範囲内かチェックする
  if (pitch < -kPiOver2) {
    pitch = -kPi - pitch;
    heading += kPi;
    bank += kPi;
  } else if (pitch > kPiOver2) {
    pitch = kPi - pitch;
    heading += kPi;
    bank += kPi;
  }

  // ジンバルロックをチェックする
  if (fabs(pitch) > kPiOver2 - 1e-4) {
    heading += bank;
    bank = 0.0f;
  } else {
    bank = wrapPi(bank);
  }

  heading = wrapPi(heading);
}

void EulerAngles::fromObjectToInertialQuaternion(const Quaternion& q) {
  float sp = -2.0f * (q.y * q.z - q.w * q.x);

  // ジンバルロックのチェック
  if (fabs(sp) > 0.999f) {
    pitch = kPiOver2 * sp;
    heading = atan2(-q.x * q.z + q.w * q.y, 0.5f - q.y * q.y - q.z * q.z);
    bank = 0.0f;
  } else {
    pitch = asin(sp);
    heading = atan2(q.x * q.z + q.w * q.y, 0.5f - q.x * q.x - q.y * q.y);
    bank = atan2(q.x * q.y + q.w * q.z, 0.5f - q.x * q.x - q.z * q.z);
  }
}

void EulerAngles::fromInertialToObjectQuaternion(const Quaternion& q) {
  float sp = -2.0f * (q.y * q.z + q.w * q.x);

  // ジンバルロックのチェック
  if (fabs(sp) > 0.999f) {
    pitch = kPiOver2 * sp;

    heading = atan2(-q.x * q.z - q.w * q.y, 0.5f - q.y * q.y - q.z * q.z);
    bank = 0.0f;
  } else {
    pitch = asin(sp);
    heading = atan2(q.x * q.z - q.w * q.y, 0.5f - q.x * q.x - q.y * q.y);
    bank = atan2(q.x * q.y - q.w * q.z, 0.5f - q.x * q.x - q.z * q.z);
  }
}

void EulerAngles::fromObjectToWorldMatrix(const Matrix4x3& m) {
  float sp = -m.m32;

  // ジンバルロックのチェック
  if (fabs(sp) > 0.999f) {
    pitch = kPiOver2 * sp;
    heading = atan2(-m.m23, m.m11);
    bank = 0.0f;
  } else {
    heading = atan2(m.m31, m.m33);
    pitch = asin(sp);
    bank = atan2(m.m12, m.m22);
  }
}

void EulerAngles::fromWorldToObjectMatrix(const Matrix4x3& m) {
  float sp = -m.m23;

  // ジンバルロックのチェック
  if (fabs(sp) > 0.999f) {
    pitch = kPiOver2 * sp;
    heading = atan2(-m.m31, m.m11);
    bank = 0.0f;
  } else {
    heading = atan2(m.m13, m.m33);
    pitch = asin(sp);
    bank = atan2(m.m21, m.m22);
  }
}

void EulerAngles::fromRotationMatrix(const RotationMatrix& m) {
  float sp = -m.m23;

  // ジンバルロックのチェック
  if (fabs(sp) > 0.999f) {
    pitch = kPiOver2 * sp;
    heading = atan2(-m.m31, m.m11);
    bank = 0.0f;
  } else {
    heading = atan2(m.m13, m.m33);
    pitch = asin(sp);
    bank = atan2(m.m21, m.m22);
  }
}

