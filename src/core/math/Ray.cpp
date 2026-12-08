#include "Core/Ray.h"

RayTracer::Ray::Ray(const Vec3 &origin, const Vec3 &direction)
    : origin(origin), direction(direction) {}

Vec3 RayTracer::Ray::getOrigin() const
{
    return origin;
}

Vec3 RayTracer::Ray::getDirection() const
{
    return direction;
}

Vec3 RayTracer::Ray::at(double t) const
{
    return origin + (direction * t);
}