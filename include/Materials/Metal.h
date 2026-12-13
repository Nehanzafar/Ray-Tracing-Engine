#pragma once
#ifndef METAL_H
#define METAL_H
#include "Materials/Material.h"
#include "Core/Hittable.h"
#include "RTConstants.h"

// Using the lambertian model for this material type
namespace RayTracer
{
    class Metal : public Material
    {
    private:
        Color albedo;
        double fuzz;

    public:
        Metal(const Color &albedo, double fuzz) : albedo(albedo), fuzz(fuzz) {};

        bool scatter(const Ray &r_int, const HitRecord &rec,
                     Color &attenuation, Ray &scattered) const override;
    };
}

#endif