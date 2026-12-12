#include "Materials/Metal.h"
using namespace RayTracer;

bool Metal::scatter(

    const Ray &r_int, const HitRecord &rec, Color &attenuation, Ray &scattered) const
{
    Vec3 reflected = Vec3::reflect(r_int.getDirection(), rec.normal);
    reflected = Vec3::unit_vector(reflected) + (Vec3::random_unit_vector() * fuzz);
    scattered = Ray(rec.point, reflected);
    attenuation = albedo;
    return ((scattered.getDirection()).dot(rec.normal) > 0);
}
