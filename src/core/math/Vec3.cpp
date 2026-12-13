#include <iostream>
#include "Math/Vec3.h"
#include <cmath>
#include "RTConstants.h"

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
// Length: Calculates Magnitude
double Vec3::length() const
{
    return sqrt((x * x) + (y * y) + (z * z));
}
double Vec3::length_squared() const
{
    return ((x * x) + (y * y) + (z * z));
}
// Normalization: Returns a unit vector in the same direction.
Vec3 Vec3::normalized() const
{
    double len = length();
    if (len == 0.0)
        return Vec3(0.0, 0.0, 0.0);

    return Vec3(x / len, y / len, z / len);
}

Vec3 Vec3::random()
{
    return Vec3(random_double(), random_double(), random_double());
}

Vec3 Vec3::random(double min, double max)
{
    return Vec3(random_double(min, max), random_double(min, max), random_double(min, max));
}

Vec3 Vec3::random_unit_vector()
{
    while (true)
    {
        Vec3 p = Vec3::random(-1, 1);
        double lensq = p.length_squared();
        if (1e-160 < lensq && lensq <= 1)
        {
            return p * (1 / lensq);
        }
    }
}

bool Vec3::near_zero() const
{
    double s = 1e-8;
    return (std::fabs(x) < s) && (std::fabs(y) < s) && (std::fabs(z) < s);
}

Vec3 Vec3::reflect(const Vec3 &v, const Vec3 &n)
{
    return v - ((n * v.dot(n) * 2));
}

Vec3 Vec3::unit_vector(const Vec3 &v)
{
    return v * (1 / v.length());
}

Vec3 Vec3::refract(const Vec3 &uv, const Vec3 &n, double etai_over_etat)
{
    auto cos_theta = std::fmin(uv.dot(n) * -1, 1.0);
    Vec3 r_out_perp = (uv + n * cos_theta) * etai_over_etat;
    Vec3 r_out_parallel = n * (-std::sqrt(std::fabs(1.0 - r_out_perp.length_squared())));
    return r_out_perp + r_out_parallel;
}

Vec3 Vec3::random_in_unit_disk()
{
    while (true)
    {
        Vec3 p = Vec3(random_double(-1, 1), random_double(-1, 1), 0);
        if (p.length_squared() < 1)
            return p;
    }
}