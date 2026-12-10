#pragma once
#ifndef SPHERE_H
#define SPHERE_H
#include "Core/Hittable.h"
#include "Math/Vec3.h"
#include "Core/Ray.h"

// Vertices in counter-clockwise order (seen from the front) give the
// outward normal (v1 - v0) x (v2 - v0).
class Triangle : public Hittable {
private:
    Vec3 v0_, v1_, v2_;
    Vec3 edge1_, edge2_; // precomputed: v1 - v0, v2 - v0
    Vec3 normal_;        // precomputed, normalized
    const Material* material_;
public:
    Triangle(const Vec3& v0, const Vec3& v1, const Vec3& v2, const Material* material);

    bool hit(const RayTracer::Ray& ray, double t_min, double t_max, HitRecord& record) const override;

    const Vec3& v0() const { return v0_; }
    const Vec3& v1() const { return v1_; }
    const Vec3& v2() const { return v2_; }
    const Vec3& normal() const { return normal_; }


};

#endif