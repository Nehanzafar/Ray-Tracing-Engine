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
    //Real hit so we will save the results
    record.t = root;
    record.point = ray.at(root);
    const Vec3 outward_normal = (record.point - center_) * (1.0 / radius_);
    record.set_face_normal(ray, outward_normal);
    record.material = material_;
    return true;
}

// Sphere::hit  -  ray-sphere intersection (quadratic equation)

// Notation:  . = dot product
//
// Ray:     P(t) = O + t*D          (O = origin, D = direction)
// Sphere:  (P - C) . (P - C) = r^2  (C = center, r = radius)
//
// Substitute ray into sphere, with oc = O - C:
//   (oc + t*D) . (oc + t*D) = r^2
//   (D . D) t^2 + 2 (oc . D) t + (oc . oc - r^2) = 0
//
// Quadratic  a t^2 + b t + c = 0,  using h = b / 2:
//   a = D . D
//   h = oc . D
//   c = oc . oc - r^2
//
// Discriminant:
//   disc = h^2 - 4* (a*c)
//   disc < 0  -> miss
//   disc = 0  -> ray touches sphere once
//   disc > 0  -> ray enters and exits (two hits)
//
// Roots:
//   t1 = (-h - sqrt(disc)) / a      (nearer hit, tried first)
//   t2 = (-h + sqrt(disc)) / a      (farther hit, used if t1 is out of range)
//
// Hit condition:  t_min < t < t_max
//
// Results:
//   Hit point:       P = O + t*D
//   Outward normal:  N = (P - C) / r
//   Front face:      D . N < 0  ->  front_face = true,  normal =  N
//                    D . N >= 0 ->  front_face = false, normal = -N