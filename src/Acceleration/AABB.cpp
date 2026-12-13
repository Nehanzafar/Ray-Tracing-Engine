#include <iostream>
using namespace std;
#include "Acceleration/AABB.h"
#include <algorithm> // std::min, std::max

namespace
{
    // Read one component of a Vec3 by axis number: 0 = x, 1 = y, 2 = z
    double component(const Vec3 &v, int axis){
        if (axis == 0)  return v.x;
        if (axis == 1)  return v.y;
        return v.z;
    }

    // Smallest interval containing both a and b
    //   Formula:  [min(a.min, b.min), max(a.max, b.max)]
    Interval unionOf(const Interval &a, const Interval &b)
    {
        return Interval(min(a.min, b.min), max(a.max, b.max));
    }
}

// Constructors
AABB::AABB(const Interval &x, const Interval &y, const Interval &z):x(x), y(y), z(z)
{
    padToMinimums();
}

// Two corners in any order: for each axis take the smaller value as min
// and the larger as max.
AABB::AABB(const Vec3 &a, const Vec3 &b): x(min(a.x, b.x), max(a.x, b.x)),y(min(a.y, b.y), max(a.y, b.y)),z(min(a.z, b.z), max(a.z, b.z))
{
    padToMinimums();
}
// Union of two boxes: on every axis, stretch to cover both.
AABB::AABB(const AABB &a, const AABB &b): x(unionOf(a.x, b.x)),y(unionOf(a.y, b.y)),z(unionOf(a.z, b.z)){}

// Helpers
const Interval &AABB::axis(int n) const
{
    if (n == 0)     return x;
    if (n == 1)     return y;
    return z;
}

int AABB::longestAxis() const
{
    const double sx = x.size();
    const double sy = y.size();
    const double sz = z.size();

    if (sx >= sy && sx >= sz)   return 0;
    if (sy >= sz)       return 1;
    return 2;
}

// Centre of the box
//Formula:  centre = ((x.min + x.max) / 2, (y.min + y.max) / 2, (z.min + z.max) / 2)
Vec3 AABB::centroid() const{
    return Vec3((x.min + x.max) * 0.5,(y.min + y.max) * 0.5,(z.min + z.max) * 0.5);
}

// Grow any side thinner than kMinThickness, keeping it centred.
void AABB::padToMinimums()
{
    auto pad = [](Interval &iv)
    {
        if (iv.size() < kMinThickness)
        {
            const double half = kMinThickness * 0.5;
            iv = Interval(iv.min - half, iv.max + half);
        }
    };
    pad(x);
    pad(y);
    pad(z);
}

// Ray-box intersection: the slab method
// A box is where three "slabs" overlap: the space between two x planes,
// between two y planes and between two z planes.

// For each axis, work out the t values where the ray crosses that slab's two planes:
//   Ray:      P(t) = O + t*D
//   Plane:    P.axis = min    ->  t0 = (min - O.axis) / D.axis
//   Plane:    P.axis = max    ->  t1 = (max - O.axis) / D.axis
//   If D.axis < 0 the ray meets max first, so swap t0 and t1.

// The ray is inside the box only while it is inside ALL three slabs at once, so we keep shrinking one shared range [ray_t.min, ray_t.max]:
//ray_t.min = biggest  "enter" value seen so far
// ray_t.max = smallest "exit"  value seen so far
// If the range ever becomes empty (max <= min), the ray misses the box.
//
// Division by zero: if D.axis = 0 the ray is parallel to that slab and
// 1/0 gives +-infinity. The comparisons below still work, and a NaN
// (0 * infinity) compares false, so the range is simply left unchanged.
bool AABB::hit(const RayTracer::Ray &ray, Interval ray_t) const{
    const Vec3 origin = ray.getOrigin();
    const Vec3 direction = ray.getDirection();

    for (int a = 0; a < 3; a++){
        const Interval &slab = axis(a);
        const double invD = 1.0 / component(direction, a);
        const double o = component(origin, a);

        double t0 = (slab.min - o) * invD;
        double t1 = (slab.max - o) * invD;
        if (invD < 0.0){swap(t0, t1);}

        // Shrink the shared range to where the ray is inside this slab too
        if (t0 > ray_t.min)     ray_t.min = t0;
        if (t1 < ray_t.max)     ray_t.max = t1;
        if (ray_t.max <= ray_t.min)     return false; // ranges don't overlap: the ray misses the box
    }
    return true;
}