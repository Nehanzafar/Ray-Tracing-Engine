#pragma once
#ifndef TRIANGLE_H
#define TRIANGLE_H
#include "Core/Hittable.h"
#include "RTConstants.h"
#include "Materials/Material.h"

// Vertices in counter-clockwise order (seen from the front) give the
// outward normal (v1 - v0) x (v2 - v0).
class Triangle : public Hittable
{
private:
    Vec3 v0_, v1_, v2_;
    Vec3 edge1_, edge2_; // precomputed: v1 - v0, v2 - v0
    Vec3 normal_;        // precomputed, normalized
    const std::shared_ptr<RayTracer::Material> material_;

public:
    Triangle(const Vec3 &v0, const Vec3 &v1, const Vec3 &v2, const std::shared_ptr<RayTracer::Material> material);

    bool hit(const RayTracer::Ray &ray, Interval ray_t, HitRecord &record) const override;
    //bounding box for the BVH
    bool boundingBox(AABB &outBox) const override;
    
    const Vec3 &v0() const { return v0_; }
    const Vec3 &v1() const { return v1_; }
    const Vec3 &v2() const { return v2_; }
    const Vec3 &normal() const { return normal_; }
};

#endif