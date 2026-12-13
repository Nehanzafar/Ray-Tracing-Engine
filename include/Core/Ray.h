#pragma once
#ifndef RAY_H
#define RAY_H
#include "Math/Vec3.h"

namespace RayTracer
{

    class Ray
    {
    private:
        Vec3 origin;
        Vec3 direction;

    public:
        Ray() = default;
        Ray(const Vec3 &origin, const Vec3 &direction);
        Vec3 getOrigin() const;
        Vec3 getDirection() const;
        Vec3 at(double t) const;
    };

}
#endif