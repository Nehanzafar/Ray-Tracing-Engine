#pragma once
#ifndef PLANE_H
#define PLANE_H
#include "Core/Hittable.h"
#include "RTConstants.h"
#include "Materials/Material.h"

// Infinite plane through `point` with the given normal.
// An infinite plane has no finite bounding box, so keep planes
// outside the BVH and test them separately.
class Plane : public Hittable
{
private:
    Vec3 point_;
    Vec3 normal_; // stored normalized
    const std::shared_ptr<RayTracer::Material> material_;

public:
    Plane(const Vec3 &point, const Vec3 &normal, const std::shared_ptr<RayTracer::Material> material);

    bool hit(const RayTracer::Ray &ray, Interval ray_t, HitRecord &record) const override;
    //bounding box for the BVH
    bool boundingBox(AABB &outBox) const override;
    const Vec3 &point() const { return point_; }
    const Vec3 &normal() const { return normal_; }
};

#endif