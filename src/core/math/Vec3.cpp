#include <iostream>
#include "Math/Vec3.h"
#include "cmath"
using namespace std;

// Constructor
Vec3::Vec3(double x, double y, double z) : x(x), y(y), z(z) {}
// Vector addition
Vec3 Vec3::operator+(const Vec3 &v) const
{
    return Vec3(x + v.x, y + v.y, z + v.z);
}
// Vector subtraction
Vec3 Vec3::operator-(const Vec3 &v) const
{
    return Vec3(x - v.x, y - v.y, z - v.z);
}
// Scalar multiplication
Vec3 Vec3::operator*(double t) const
{
    return Vec3(x * t, y * t, z * t);
}
// Dot product: Calculates the scalar product of two vectors.
double Vec3::dot(const Vec3 &v) const
{
    return (x * v.x) + (y * v.y) + (z * v.z);
}
// Cross product: Calculates a vector perpendicular to both vectors.
Vec3 Vec3::cross(const Vec3 &v) const
{
    return Vec3((y * v.z) - (z * v.y),
                (z * v.x) - (x * v.z),
                (x * v.y) - (y * v.x));
}
// Length: Clculates Magnitude
double Vec3::length() const
{
    return sqrt((x * x) + (y * y) + (z * z));
}
// Normalization: Returns a unit vector in the same direction.
Vec3 Vec3::normalized() const
{
    double len = length();
    if (len == 0.0)
        return Vec3(0.0, 0.0, 0.0);

    return Vec3(x / len, y / len, z / len);
}
