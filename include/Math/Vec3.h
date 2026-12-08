#pragma once
#ifndef VEC3_H
#define vec3_h

#include <iostream>
using namespace std;

class Vec3 {
public:
    double x, y, z;

    // Constructor:
    Vec3(double x, double y, double z);
    // Vector addition
    Vec3 operator+(const Vec3& v) const;
    // Vector subtraction
    Vec3 operator-(const Vec3& v) const;
    // Scalar multiplication
    Vec3 operator*(double t) const;
    // Dot product: Calculates the scalar product of two vectors.
    double dot(const Vec3& v) const;
    // Cross product: Calculates a vector perpendicular to both vectors.
    Vec3 cross(const Vec3& v) const;
    // Length: Clculates Magnitude
    double length() const;
    // Normalization: Returns a unit vector in the same direction.
    Vec3 normalized() const;
};
#endif