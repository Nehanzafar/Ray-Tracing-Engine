#pragma once
#ifndef HITTABLE_H
#define HITTABLE_H

#include "RTConstants.h"
#include "Materials/Material.h"
#include "Acceleration/AABB.h"

namespace RayTracer
{
    class Material; // forward declaration
}

// Everything the shading system needs to know about a single ray-object hit.
struct HitRecord
{
    Vec3 point{0.0, 0.0, 0.0};
    Vec3 normal{0.0, 0.0, 0.0}; // always points against the incoming ray
    double t = 0.0;
    bool front_face = true; // true if the ray hit the outside of the surface
    std::shared_ptr<RayTracer::Material> material = nullptr;

    // outward_normal must be unit length.
    void set_face_normal(const RayTracer::Ray &ray, const Vec3 &outward_normal)
    {
        front_face = ray.getDirection().dot(outward_normal) < 0.0;
        normal = front_face ? outward_normal : outward_normal * -1.0;
    }
};

class Hittable
{
public:
    // Returns true if the ray hits this object with t in the open range (t_min, t_max).
    // On a hit, record is filled in.
    virtual bool hit(const RayTracer::Ray &ray, Interval ray_t, HitRecord &record) const = 0;

    // the smallest axis-aligned box that contains this object
    virtual bool boundingBox(AABB &outBox) const = 0;
    virtual ~Hittable() = default;
};

#endif