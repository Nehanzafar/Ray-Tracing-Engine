#include "Geometry/Sphere.h"
#include <cmath>
#include <stdexcept>

Sphere::Sphere(const Vec3 &center, double radius, const RayTracer::Material *material) : center_(center), radius_(radius), material_(material)
{
    if (radius <= 0)
    {
        throw std::invalid_argument("Sphere radius must be positive");
    }
}

// Solve |O + tD - C|^2 = r^2, a quadratic in t:
//   a t^2 + 2 b t + c = 0, with a = D.D, h = (O-C).D, c = (O-C).(O-C) - r^2
bool Sphere::
    hit(const RayTracer::Ray &ray, double t_min, double t_max, HitRecord &record) const
{
    const Vec3 oc = ray.getOrigin() - center_;
    const double a = ray.getDirection().dot(ray.getDirection());
    const double b = oc.dot(ray.getDirection());
    const double c = oc.dot(oc) - radius_ * radius_;

    const double discriminant = b * b - (a * c);
    if (discriminant < 0.0)
    {
        return false;
    }
    const double sqrt_d = std::sqrt(discriminant);
    // Try the nearer root first; fall back to the farther one
    // (that happens when the ray starts inside the sphere, e.g. glass).
    // This checks it satisfies the lower bound then check the upper bound if it doesnt satisfy lower don't check upper
    double root = (-b - sqrt_d) / a;
    if (root <= t_min || root >= t_max)
    {
        root = (-b + sqrt_d) / a;
        if (root <= t_min || root >= t_max)
        {
            return false;
        }
    }

    record.t = root;
    record.point = ray.at(root);
    const Vec3 outward_normal = (record.point - center_) * (1.0 / radius_);
    record.set_face_normal(ray, outward_normal);
    record.material = material_;
    return true;
}