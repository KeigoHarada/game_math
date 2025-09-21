cmake_minimum_required(VERSION 4.0)
project(game_math)

set(CMAKE_CXX_STANDARD 23)

add_executable(game_math main.cpp
        Vector3.h
        MathUtil.h
        MathUtil.cpp
        EulerAngles.h
        EulerAngles.cpp
        Quaternion.h
        Quaternion.cpp
        RotationMatrix.cpp
        RotationMatrix.h
        Matrix4x3.cpp
        Matrix4x3.h)
