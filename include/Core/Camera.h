#pragma once
#ifndef CAMERA_H
#define CAMERA_H
#include "Core/Ray.h"
#include "Math/Vec3.h"

namespace RayTracer
{

    class Camera
    {
    private:
        Vec3 origin;
        Vec3 horizontal;
        Vec3 vertical;
        Vec3 lowerLeftCorner;

    public:
        Camera(
            const Vec3 &lookFrom,
            const Vec3 &lookAt,
            const Vec3 &up,
            double verticalFov,
            double aspectRatio);
        Ray getRay(double u, double v) const;
    };
}

#endif