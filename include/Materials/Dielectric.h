#pragma once
#ifndef DIELECTRIC_H
#define DIELECTRIC_H
#include "Materials/Material.h"
namespace RayTracer
{

    class Dielectric : public Material
    {
    private:
        double refraction_index;
        static double reflectance(double cosine, double refraction_index);
    public:
        Dielectric(double refraction_index) : refraction_index(refraction_index) {};
        bool scatter(
            const Ray &r_int, const HitRecord &rec,
            Color &attenuation, Ray &scattered) const override;
    };

}
#endif