#include "Core/Camera.h"
#include <cmath>
using namespace RayTracer;

Camera::Camera(
    const Vec3 &lookFrom,
    const Vec3 &lookAt,
    const Vec3 &up,
    double verticalFov,
    double aspectRatio)
        : origin(lookFrom),
            horizontal(lookFrom),
            vertical(lookFrom),
            lowerLeftCorner(lookFrom)
{
    // Calculating The Three perpendicular vectors for the camera
    Vec3 W = origin - lookAt;
    W.normalized();
    Vec3 U = up;
    U.cross(W);
    U.normalized();
    Vec3 V = U;
    V.cross(W);

    // Calculate the viewport height
    constexpr double pi = 3.14159265358979323846;
    double theta = verticalFov * pi / 180.0;
    double ViewportHeight = 2 * tan(theta / 2);
    double ViewportWidth = aspectRatio * ViewportHeight;

    this->horizontal = U * ViewportWidth;
    this->vertical = V * ViewportHeight;

    this->lowerLeftCorner = origin - (horizontal * 0.5) - (vertical * 0.5) - W;
}

Ray Camera::getRay(double u, double v) const
{
    Vec3 pixelPoint = lowerLeftCorner + (horizontal * u) + (vertical * v);
    Vec3 direction = (pixelPoint - origin).normalized();

    return Ray(origin, direction);
}