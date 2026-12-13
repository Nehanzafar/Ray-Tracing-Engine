#include "Materials/Dielectric.h"
#include "RTConstants.h"
using namespace RayTracer;

bool Dielectric::scatter(

    const Ray &r_int, const HitRecord &rec,
    Color &attenuation, Ray &scattered) const
{
    attenuation = Color::white();
    double ri = rec.front_face ? (1.0 / refraction_index) : refraction_index;

    Vec3 unit_direction = Vec3::unit_vector(r_int.getDirection());

    // Calculating for total internal reflection
    double cos_theta = std::clamp(
        -unit_direction.dot(rec.normal),
        0.0,
        1.0);
    double sin_theta = std::sqrt(std::max(0.0, 1.0 - cos_theta * cos_theta));

    bool cannot_refract = ri * sin_theta > 1.0;
    Vec3 direction;
    if (cannot_refract || reflectance(cos_theta, ri) > random_double())
    {
        direction = Vec3::reflect(unit_direction, rec.normal);
    }
    else
        direction = Vec3::refract(unit_direction, rec.normal, ri);

    scattered = Ray(rec.point + direction * 0.0001, direction);
    return true;
}

double Dielectric::reflectance(double cosine, double refraction_index)
{
    // Use Schlicks apporximation for reflectance
    double r0 = (1 - refraction_index) / (1 + refraction_index);
    r0 = r0 * r0;
    return r0 + (1 - r0) * std::pow((1 - cosine), 5);
}