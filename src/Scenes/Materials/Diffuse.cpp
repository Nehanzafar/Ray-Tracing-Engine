#include "Materials/Diffuse.h"
using namespace RayTracer;

bool Diffuse::scatter(

    const Ray &r_int, const HitRecord &rec, Color &attenuation, Ray &scattered) const
{
    Vec3 scatter_direction = rec.normal + Vec3::random_unit_vector();
    // catch degenerate scatter direction
    if (scatter_direction.near_zero())
    {
        scatter_direction = rec.normal;
    }

    scattered = Ray(rec.point, scatter_direction);
    attenuation = albedo;
    return true;
}
