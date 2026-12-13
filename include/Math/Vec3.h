#pragma once
#ifndef VEC3_H
#define VEC3_H

#include <iostream>
using namespace std;

class Vec3
{
public:
    double x, y, z;

    // Constructor:
    Vec3() : x(0), y(0), z(0) {};
    Vec3(double x, double y, double z);
    // Vector addition
    Vec3 operator+(const Vec3 &v) const;
    // Vector subtraction
    Vec3 operator-(const Vec3 &v) const;
    // Scalar multiplication
    Vec3 operator*(double t) const;
    // Dot product: Calculates the scalar product of two vectors.
    double dot(const Vec3 &v) const;
    // Cross product: Calculates a vector perpendicular to both vectors.
    Vec3 cross(const Vec3 &v) const;
    // Length: Clculates Magnitude
    double length() const;
    double length_squared() const;
    // Normalization: Returns a unit vector in the same direction.
    Vec3 normalized() const;
    static Vec3 random();
    static Vec3 random(double min, double max);
    static Vec3 random_unit_vector();
    bool near_zero() const;
    static Vec3 reflect(const Vec3 &v, const Vec3 &n);
    static Vec3 unit_vector(const Vec3 &v);
    static Vec3 refract(const Vec3 &uv, const Vec3 &n, double etai_over_etat);
    static Vec3 random_in_unit_disk();

};
#endif