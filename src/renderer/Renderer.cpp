#include "Rendering/Renderer.h"
#include <algorithm>
#include <cmath>
#include <random>
#include "Geometry/Sphere.h"

void Renderer::render(
    const Scene &scene,
    const RayTracer::Camera &camera,
    RayTracer::ImageBuffer &image)
{
    int width = image.getWidth();
    int height = image.getHeight();

    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            double u = (x + 0.5) / height;
            double v = 1.0 - (y + 0.5) / height;

            RayTracer::Ray ray = camera.getRay(u, v);

            RayTracer::Color pixelColor = traceRay(ray, scene);

            // temporary need rayyan to implement color
            image.setPixel(
                x, y,
                static_cast<uint8_t>(255 * std::clamp(pixelColor.r, 0.0, 1.0)),
                static_cast<uint8_t>(255 * std::clamp(pixelColor.g, 0.0, 1.0)),
                static_cast<uint8_t>(255 * std::clamp(pixelColor.b, 0.0, 1.0))

            );
        }
    }
}

RayTracer::Color Renderer::traceRay(const RayTracer::Ray &ray, const Scene &scene)
{
    const Vec3 center(7, 0, -5);
    Sphere sphere(center, 1, &Material());

    HitRecord h;
    if (sphere.hit(ray, 0, 1, h))
    {
        return RayTracer::Color(1.0, 0.0, 0.0);
    }

    Vec3 direction = ray.getDirection();

    double t = 0.5 * (direction.y + 1.0);

    // Lerping technique
    return (RayTracer::Color(1.0, 1.0, 1.0) * (0.5 - t)) + (RayTracer::Color(0.5, 0.7, 1.0) * t);
}