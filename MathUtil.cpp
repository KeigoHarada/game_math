//
// Created by 原田啓吾 on 2025/09/17.
//
#include <math.h>
#include "MathUtil.h"

// -pi ~ piで値を返す
float wrapPi(float theta) {
  theta += kPi;
  theta -= floor(theta * k1Over2Pi) * k2Pi;
  theta -= kPi;
  return theta;
}

// 0 ~ piの間で値を返す。不正な値はもっとも近い値にクランプされる
float safeAcos(const float x) {
  if (x <= -1.0f) {
    return kPi;
  }
  if (x >= 1.0f) {
    return 0.0f;
  }

  return acos(x);
}