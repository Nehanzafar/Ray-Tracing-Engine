#pragma once
#ifndef DIFFUSE_H
#define DIFFUSE_H
#include "Materials/Material.h"
#include "Core/Hittable.h"
#include "RTConstants.h"

// Using the lambertian model for this material type
namespace RayTracer
{

    class Diffuse : public Material
    {
    private:
        Color albedo;

    public:
        Diffuse(const Color &albedo) : albedo(albedo) {};

        bool scatter(const Ray &r_int, const HitRecord &rec,
                     Color &attenuation, Ray &scattered) const override;
    };
}

#endif