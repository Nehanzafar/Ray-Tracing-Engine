#include "Geometry/Plane.h"

#include <cmath>
#include <stdexcept>

namespace
{
    constexpr double kParallelEpsilon = 1e-8;
}

Plane::Plane(const Vec3 &point, const Vec3 &normal, const std::shared_ptr<RayTracer::Material> material) : point_(point), normal_(normal), material_(material)
{

    if (normal.length() < 1e-12)
    {
        throw std::invalid_argument("Plane normal must not be the zero vector");
    }
    // Make the normal length 1. Lighting needs unit normals. Doing it once here means hit() never has to do it.
    normal_ = normal.normalized();
}

// Plane bounding box
// An infinite plane has no finite box. Returning false tells the Scene to keep planes OUTSIDE the BVH and test them separately.

bool Plane::boundingBox(AABB & /*outBox*/) const
{
    return false;
}
bool Plane::hit(const RayTracer::Ray &ray, Interval ray_t, HitRecord &record) const
{

    const double denom = ray.getDirection().dot(normal_);
    if (std::fabs(denom) < kParallelEpsilon)
    {
        return false; // parallel so no hit
    }
    const double t = (point_ - ray.getOrigin()).dot(normal_) / denom;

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

// Plane::hit  -  ray-plane intersection
//
// Notation:  . = dot product,  |a| = absolute value
//
// Ray:    P(t) = O + t*D           (O = origin, D = direction)
// Plane:  (P - P0) . N = 0          (P0 = point on plane, N = unit normal)
//
// Substitute ray into plane:
//   (O + t*D - P0) . N = 0
//   t = ((P0 - O) . N) / (D . N)
//
// Steps:
//   denom = D . N
//   |denom| < epsilon  -> ray parallel to plane, no hit
//   t = ((P0 - O) . N) / denom
//
// Hit condition:  t_min < t < t_max
//
// Results:
//   Hit point:   P = O + t*D
//   Front face:  D . N < 0  ->  front_face = true,  normal =  N
//                D . N >= 0 ->  front_face = false, normal = -N
