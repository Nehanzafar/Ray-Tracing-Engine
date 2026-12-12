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
    Vec3 W = (origin - lookAt).normalized();
    Vec3 U = up.cross(W).normalized();
    Vec3 V = W.cross(U);

    pixel_samples_scale = 1.0 / samples_per_pixel;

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

    Vec3 offset = sample_square();
    Vec3 pixel_sample = lowerLeftCorner +
                        (horizontal * (u + offset.x / imageWidth)) +
                        (vertical * (v + offset.y / imageHeight));
    Vec3 ray_origin = origin;
    Vec3 ray_direction = (pixel_sample - ray_origin).normalized();

    // Vec3 pixelPoint = lowerLeftCorner + (horizontal * u) + (vertical * v);
    // Vec3 direction = (pixelPoint - origin).normalized();

    return Ray(ray_origin, ray_direction);
}
// auto pixel_center = pixel00_loc + (i * pixel_delta_u) + (j * pixel_delta_v);
// auto ray_direction = pixel_center - camera_center;
// ray r(camera_center, ray_direction);

// color pixel_color = ray_color(r);

Vec3 Camera::sample_square() const
{

    // returns the vector to a random point in the [-.5, -.5]-[+.5, +.5] unit square
    return Vec3(
        random_double() - 0.5, random_double() - 0.5, 0);
}

void Camera::setSamplesPerPixel(int num)
{
    this->samples_per_pixel = num;
}

int Camera::getSamplesPerPixel()
{
    return samples_per_pixel;
}

void Camera::setImageHeight(int imageHeight)
{
    this->imageHeight = imageHeight;
}

void Camera::setImageWidth(int imageWidth)
{
    this->imageWidth = imageWidth;
}