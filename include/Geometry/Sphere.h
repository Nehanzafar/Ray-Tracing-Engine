#pragma once
#ifndef SPHERE_H
#define SPHERE_H
#include "Core/Hittable.h"
#include "RTConstants.h"
#include "Materials/Material.h"

class Sphere : public Hittable
{
private:
    Vec3 center_;
    double radius_;
    const RayTracer::Material *material_;

public:
    Sphere(const Vec3 &center, double radius, const RayTracer::Material *material);

    bool hit(const RayTracer::Ray &ray, double t_min, double t_max, HitRecord &record) const override;

    const Vec3 &center() const { return center_; }
    double radius() const { return radius_; }
};

#endif