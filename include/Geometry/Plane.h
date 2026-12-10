#pragma once
#ifndef SPHERE_H
#define SPHERE_H
#include "Core/Hittable.h"
#include "Math/Vec3.h"
#include "Core/Ray.h"

// Infinite plane through `point` with the given normal.
// An infinite plane has no finite bounding box, so keep planes
// outside the BVH and test them separately.
class Plane : public Hittable {
private:
    Vec3 point_;
    Vec3 normal_; // stored normalized
    const Material* material_;
public:
    Plane(const Vec3& point, const Vec3& normal, const Material* material);

    bool hit(const RayTracer::Ray& ray, double t_min, double t_max, HitRecord& record) const override;

    const Vec3& point() const { return point_; }
    const Vec3& normal() const { return normal_; }


};

#endif