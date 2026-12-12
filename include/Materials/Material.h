#pragma once
#ifndef MATERIAL_H
#define MATERIAL_H
#include "RTConstants.h"
#include "Core/Hittable.h"

struct HitRecord;
namespace RayTracer
{
    class Material
    {
    public:
        virtual ~Material() = default;
        virtual bool scatter(
            const Ray &r_int, const HitRecord &rec,
            Color &attenuation, Ray &scattered) const { return false; }
    };
}
#endif