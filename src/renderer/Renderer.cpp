#include "Rendering/Renderer.h"
#include "RTConstants.h"
#include "Geometry/Sphere.h"

void Renderer::render(
    const Scene &scene,
    RayTracer::ImageBuffer &image)
{
    int width = image.getWidth();
    int height = image.getHeight();

    RayTracer::Camera camera = scene.getCamera();
    camera.setImageHeight(height);
    camera.setImageWidth(width);

    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            double u = (x + 0.5) / width;
            double v = 1.0 - (y + 0.5) / height;
            RayTracer::Color pixelColor(0, 0, 0);
            for (int sample = 0; sample < camera.getSamplesPerPixel(); sample++)
            {
                RayTracer::Ray ray = (camera).getRay(u, v);
                pixelColor += traceRay(ray, scene);
            }
            pixelColor /= camera.getSamplesPerPixel();

            // RayTracer::Color pixelColor = traceRay(ray, scene);
            pixelColor.clamp();
            image.setPixel(
                x, y,
                static_cast<uint8_t>(255 * pixelColor.r),
                static_cast<uint8_t>(255 * pixelColor.g),
                static_cast<uint8_t>(255 * pixelColor.b)

            );
        }
    }
}

RayTracer::Color Renderer::traceRay(const RayTracer::Ray &ray, const Scene &scene)
{

    HitRecord rec;
    if (scene.hit(ray, Interval(0, infinity), rec))
    {
        // return (RayTracer::Color(1,0,0));
        return (RayTracer::Color(1, 1, 1) + static_cast<RayTracer::Color>(rec.normal)) * 0.5;
    }

    if (scene.getBackground() == RayTracer::Color(0, 0, 0))
    {

        Vec3 direction = ray.getDirection();

        double t = 0.5 * (direction.y + 1.0);

        // Lerping technique
        return (RayTracer::Color(1.0, 1.0, 1.0) * (0.5 - t)) + (RayTracer::Color(0.5, 0.7, 1.0) * t);
    }
    else
    {
        return scene.getBackground();
    }
}