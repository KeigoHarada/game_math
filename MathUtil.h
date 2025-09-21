//
// Created by 原田啓吾 on 2025/09/17.
//

#ifndef GAME_MATH_MATHUTIL_H
#define GAME_MATH_MATHUTIL_H
#include <math.h>

const float kPi = 3.14159265358979323846f;
const float k2Pi = kPi * 2.0f;
const float kPiOver2 = kPi / 2.0f;
const float k1OverPi = 1.0f / kPi;
const float k1Over2Pi = 1.0f / k2Pi;

// -pi~piの間にラップする
extern float wrapPi(float theta);

// 安全な逆三角関数
extern float safeAcos(float x);

// ある角度のsinとcosを計算する
inline void sinCos(float* returnSin, float* returnCos, float theta) {
  *returnSin = sin(theta);
  *returnCos = cos(theta);
}
#endif //GAME_MATH_MATHUTIL_H