#pragma once
#ifndef AABB_H
#define AABB_H

#include "RTConstants.h" 


// AABB - Axis-Aligned Bounding Box
// The smallest box, with sides parallel to the x, y and z axes, that completely contains an object (or a group of objects).
// It is stored as three intervals, one per axis:
//x = [min x, max x],  y = [min y, max y],  z = [min z, max z].

class AABB
{
private:
    // Every side is made at least this thick.
    static constexpr double kMinThickness = 0.0001;
    // Grow any side thinner than kMinThickness, keeping it centred
    void padToMinimums();
public:
    Interval x, y, z;
    // Empty box (contains nothing)
    AABB() = default;
    // Box from three intervals.
    AABB(const Interval &x, const Interval &y, const Interval &z);
    // Box from two opposite corner points, given in any order.
    AABB(const Vec3 &a, const Vec3 &b);
    // Smallest box that contains BOTH boxes (the union of a and b).
    AABB(const AABB &a, const AABB &b);
    // Interval for one axis: 0 = x, 1 = y, 2 = z
    const Interval &axis(int n) const;
    // Which axis is the box longest along? (0, 1 or 2)
    // The BVH splits objects along this axis.
    int longestAxis() const;
    // Centre point of the box. The BVH sorts objects by this.
    Vec3 centroid() const;
    
    bool hit(const RayTracer::Ray &ray, Interval ray_t) const;
};
#endif