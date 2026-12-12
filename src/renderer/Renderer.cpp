#include "Rendering/Renderer.h"
#include "RTConstants.h"
#include "Geometry/Sphere.h"

float randomFloat(float minVal, float maxVal)
{
    static std::mt19937 gen(std::random_device{}());
    std::uniform_real_distribution<float> dist(minVal, maxVal);
    return dist(gen);
}

void Renderer::render(
    const Scene &scene,
    RayTracer::ImageBuffer &image)
{
    int width = image.getWidth();
    int height = image.getHeight();

    RayTracer::Camera camera = scene.getCamera();
    camera.setImageHeight(height);
    camera.setImageWidth(width);
    int maxDepth = camera.getMaxDepth();
    int samplesPerPixel = camera.samples_per_pixel;
    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {

            double jitterU = randomFloat(-0.5, 0.5) / width;
            double jitterV = randomFloat(-0.5, 0.5) / height;

            double u = (x + 0.5) / width + jitterU;
            double v = 1.0 - (y + 0.5) / height + jitterV;

            RayTracer::Color pixelColor(0, 0, 0);
            for (int sample = 0; sample < samplesPerPixel; sample++)
            {
                RayTracer::Ray ray = (camera).getRay(u, v);
                pixelColor += traceRay(ray, maxDepth, scene);
            }
            pixelColor /= samplesPerPixel;

            pixelColor = pixelColor.gamma_correct(2);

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

RayTracer::Color Renderer::traceRay(const RayTracer::Ray &ray, int depth, const Scene &scene)
{

    if (depth <= 0)
        return RayTracer::Color::black();

    HitRecord rec;
    if (scene.hit(ray, Interval(0, infinity), rec))
    {
        RayTracer::Ray scattered;
        RayTracer::Color attenuation;
        if (rec.material->scatter(ray, rec, attenuation, scattered))
            return attenuation * traceRay(scattered, depth - 1, scene);
        return RayTracer::Color::black();
    }

    if (scene.getBackground() == RayTracer::Color::black())
    {

        Vec3 direction = ray.getDirection();

        double t = 0.5 * (direction.y + 1.0);

        // Lerping technique
        return (RayTracer::Color::white() * (0.5 - t)) + (RayTracer::Color(0.5, 0.7, 1.0) * t);
    }
    else
    {
        return scene.getBackground();
    }
}