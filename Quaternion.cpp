//
// Created by 原田啓吾 on 2025/09/18.
//
#include <math.h>
#include <assert.h>

#include "Quaternion.h"
#include "MathUtil.h"
#include "Vector3.h"
#include "EulerAngles.h"

const auto kQuaternionIdentity = Quaternion{0, 0, 0, 1};

void Quaternion::setToRotateAboutX(const float theta) {
  const float thetaOver2 = theta * 0.5f;

  w = cos(thetaOver2);
  x = sin(thetaOver2);
  y = 0.0f;
  z = 0.0f;
}

void Quaternion::setToRotateAboutY(const float theta) {
  const float thetaOver2 = theta * 0.5f;

  w = cos(thetaOver2);
  x = 0.0f;
  y = sin(thetaOver2);
  z = 0.0f;
}

void Quaternion::setToRotateAboutZ(const float theta) {
  const float thetaOver2 = theta * 0.5f;
  w = cos(thetaOver2);
  x = 0.0f;
  y = 0.0f;
  z = sin(thetaOver2);
}

void Quaternion::setToRotateAboutAxis(const Vector3& axis, float theta) {
  assert(fabs(vectorMag(axis)) - 1.0f < .01f);
  float thetaOver2 = theta * 0.5f;
  float sinThetaOver2 = sin(thetaOver2);

  w = cos(thetaOver2);
  x = axis.x * sinThetaOver2;
  y = axis.y * sinThetaOver2;
  z = axis.z * sinThetaOver2;
}

void Quaternion::setToRotateObjectToInternal(const EulerAngles& orientation) {
  float sp, sb, sh;
  float cp, cb, ch;
  sinCos(&sp, &cp, orientation.pitch * 0.5f);
  sinCos(&sb, &cb, orientation.bank * 0.5f);
  sinCos(&sh, &ch, orientation.bank * 0.5f);

  w = ch * cp * cb + sh * sp * sb;
  x = ch * sp * cb + sh * cp * sb;
  y = -ch * sp * sb + sh * cp * cb;
  z = -sh * sp * cb + ch * cp * sb;
}

void Quaternion::setToRotateObjectToObject(const EulerAngles& orientation) {
  float sp, sb, sh;
  float cp, cb, ch;
  sinCos(&sp, &cp, orientation.pitch * 0.5f);
  sinCos(&sb, &cb, orientation.bank * 0.5f);
  sinCos(&sh, &ch, orientation.bank * 0.5f);
  w = ch * cp * cb + sh * sp * sb;
  x = -ch * sp * cb - sh * cp * sb;
  y = ch * sp * sb - sh * cb * cp;
  z = sh * sp * cb - ch * cp * sh;
}

Quaternion Quaternion::operator*(const Quaternion& q) const {
  Quaternion result{};

  result.w = w * q.w - x * q.x - y * q.y - z * q.z;
  result.x = w * q.x + x * q.w + z * q.y - y * q.z;
  result.y = w * q.y + x * q.w + x * q.z - z * q.x;
  result.z = w * q.z + z * q.w - y * q.x - x * q.y;

  return result;
}

Quaternion& Quaternion::operator*=(const Quaternion& q) {
  *this = *this * q;
  return *this;
}

void Quaternion::normalize() {
  float mag = (float)sqrt(w * w + x * x + y * y + z * z);
  if (mag > 0.0f) {
    float oneOverMag = 1.0f / mag;
    w *= oneOverMag;
    x *= oneOverMag;
    y *= oneOverMag;
    z *= oneOverMag;
  } else {
    assert(false);
    identity();
  }
}

float Quaternion::getRotationAngle() const {
  const float thetaOver2 = safeAcos(w);
  return thetaOver2 * 2.0f;
}

Vector3 Quaternion::getRotationAxis() const {
  // w = cos(theta/2), sin^2 + cos^2 = 1より
  const float sinThetaOver2Sq = 1.0f - w * w;
  if (sinThetaOver2Sq <= 0.0f) {
    return Vector3(1.0f, 0.0f, 0.0f);
  }

  // 1/ sin(theta/2)
  const float oneOverSinThetaOver2 = 1.0f / sqrt(sinThetaOver2Sq);

  return Vector3(x * oneOverSinThetaOver2, y * oneOverSinThetaOver2,
                 z * oneOverSinThetaOver2);
}

float dotProduct(const Quaternion& q1, const Quaternion& q2) {
  return q1.w * q2.w + q1.x * q2.x + q1.y * q2.y + q1.z * q2.z;
}

Quaternion slerp(const Quaternion& q1, const Quaternion& q2, float t) {
  if (t < 0.0f) return q1;
  if (t > 1.0f) return q2;

  float cosOmega = dotProduct(q1, q2);

  float q1w = q1.w;
  float q1x = q1.x;
  float q1y = q1.y;
  float q1z = q1.z;
  if (cosOmega < 0.0f) {
    q1w = -q1w;
    q1x = -q1x;
    q1y = -q1y;
    q1z = -q1z;
    cosOmega = -cosOmega;
  }
  assert(cosOmega < 1.1f);

  float k0, k1;
  if (cosOmega > 0.9999f) {
    // q_0とq_1が近いときは線形補間
    k0 = 1.0f - t;
    k1 = t;
  } else {
    const float sinOmega = sqrt(1.0f - cosOmega * cosOmega);
    const float omega = atan2(sinOmega, cosOmega);
    const float oneOverSinOmega = 1.0f / sinOmega;

    // 補間パラメータ
    k0 = sin((1.0f - t) * omega) * oneOverSinOmega;
    k1 = sin(t * omega) * oneOverSinOmega;
  }
  Quaternion result{};
  result.w = k0 * q1.w + k1 * q2.w;
  result.x = k0 * q1.x + k1 * q2.x;
  result.y = k0 * q1.y + k1 * q2.y;
  result.z = k0 * q1.z + k1 * q2.z;
  return result;
}

Quaternion conjugate(const Quaternion& q) {
  Quaternion result{};
  result.w = q.w;
  result.x = -q.x;
  result.y = -q.y;
  result.z = -q.z;
  return result;
}

Quaternion pow(const Quaternion& q, float exponent) {
  // thetaが0に近いときは0除算を防ぐ
  if (fabs(q.w) > .9999f) {
    return q;
  }

  // alpha = theta/2
  const float alpha = acos(q.w);

  const float newAlpha = alpha * exponent;

  Quaternion result{};
  result.w = cos(newAlpha);
  const float mult = sin(newAlpha) / sin(alpha);
  result.x = mult * q.x;
  result.y = mult * q.y;
  result.z = mult * q.z;
  return result;
}
