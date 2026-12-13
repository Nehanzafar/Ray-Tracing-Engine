#include "Geometry/Triangle.h"

#include <cmath>
#include <stdexcept>
#include <iostream>

namespace
{
    constexpr double kParallelEpsilon = 1e-8;
}

Triangle::Triangle(const Vec3 &v0, const Vec3 &v1, const Vec3 &v2, const std::shared_ptr<RayTracer::Material> material) : v0_(v0), v1_(v1), v2_(v2), edge1_(v1 - v0), edge2_(v2 - v0),
                                                                                                                          normal_(0.0, 0.0, 0.0), material_(material)
{
    const Vec3 n = edge1_.cross(edge2_);
    if (n.length() < 1e-12)
    {
        throw std::invalid_argument("Triangle is degenerate (vertices are collinear)");
    }
    normal_ = n.normalized();
}

// Triangle bounding box
// Formula: min corner = (min of the 3 x's, min of the 3 y's, min of the 3 z's)
//          max corner = (max of the 3 x's, max of the 3 y's, max of the 3 z's)
// Built as the union of two boxes: (v0, v1) and (v2, v2).
// A flat triangle (e.g. lying in y = 0) gets a tiny thickness from AABB so the box test can still hit it.

bool Triangle::boundingBox(AABB &outBox) const
{
    outBox = AABB(AABB(v0_, v1_), AABB(v2_, v2_));
    return true;
}
// Using Moller-Trumblore Algorithm
bool Triangle::hit(const RayTracer::Ray &ray, Interval ray_t, HitRecord &record) const
{

    const Vec3 p = ray.getDirection().cross(edge2_); // helper vector which is reused for u
    // Calculating the determinant
    // det tells us how the ray crosses the triangle's plane.
    // det > 0 ray hits the FRONT of the triangle
    // det < 0 ray hits the BACK of the triangle
    // det ~ 0ray is parallel to the triangle(never intersects)

    const double det = edge1_.dot(p);

    if (std::fabs(det) < kParallelEpsilon)
    {
        return false; // returns if det is basically zero so it never intersects
    }
    const double inv_det = 1.0 / det;

    const Vec3 s = ray.getOrigin() - v0_;
    const double u = s.dot(p) * inv_det;
    if (u < 0.0 || u > 1.0)
    {
        return false; // outside triangle
    }

    const Vec3 q = s.cross(edge1_);
    const double v = ray.getDirection().dot(q) * inv_det;
    if (v < 0.0 || u + v > 1.0)
    {
        return false; // outside triangle
    }

    const double t = edge2_.dot(q) * inv_det;
    if (!ray_t.surrounds(t))
    {
        return false;
    }
    // Real hit so we will save the results
    record.t = t;
    record.point = ray.at(t);
    record.set_face_normal(ray, normal_);
    record.material = material_;
    return true;
}

// Triangle::hit  -  Moller-Trumbore ray-triangle intersection
//
// Notation:  x = cross product,  . = dot product,  |a| = absolute value
//
// Ray:        P(t) = O + t*D          (O = origin, D = direction)
// Triangle:   P(u,v) = (1 - u - v)*v0 + u*v1 + v*v2
//                    = v0 + u*e1 + v*e2
//
// Edges (precomputed in constructor):
//   e1 = v1 - v0
//   e2 = v2 - v0
//
// Normal (precomputed in constructor):
//   N = (e1 x e2) / |e1 x e2|
//   If |e1 x e2| = 0 -> degenerate triangle (points on one line)
//
// Set ray = triangle:
//   O + t*D = v0 + u*e1 + v*e2
//   -t*D + u*e1 + v*e2 = O - v0
//
// Solve with Cramer's rule:
//   s       = O - v0
//   p       = D x e2
//   q       = s x e1
//   det     = e1 . p                 (= e1 . (D x e2))
//   inv_det = 1 / det
//   u       = (s  . p) * inv_det     (= (s  . (D x e2)) / det)
//   v       = (D  . q) * inv_det     (= (D  . (s x e1)) / det)
//   t       = (e2 . q) * inv_det     (= (e2 . (s x e1)) / det)
//
// Hit conditions (checked in this order):
//   1. |det| >= epsilon          (ray not parallel to triangle)
//   2. 0 <= u <= 1               (inside along edge1)
//   3. v >= 0  and  u + v <= 1   (inside along edge2 and the far edge)
//   4. t_min < t < t_max         (in front of ray, closest so far)
//
// Results:
//   Hit point:  P = O + t*D
//   Front face: D . N < 0  ->  front_face = true,  normal =  N
//               D . N >= 0 ->  front_face = false, normal = -N