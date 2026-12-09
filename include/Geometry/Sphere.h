#pragma once
#ifndef SPHERE_H
#define SPHERE_H
#include "Core/Hittable.h"
#include "Math/Vec3.h"
#include "Core/Ray.h"

class Sphere : public Hittable {
private:
    Vec3 center_;
    double radius_;
    const Material* material_;
public:
    Sphere(const Vec3& center, double radius, const Material* material);

    bool hit(const RayTracer::Ray& ray, double t_min, double t_max, HitRecord& record) const override;

    const Vec3& center() const { return center_; }
    double radius() const { return radius_; }


};


#endif