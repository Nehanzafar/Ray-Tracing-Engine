#include "core/Scene.h"

Scene::Scene() : RTcamera(
                     Vec3(0, 0, 0),
                     Vec3(0, 0, -1),
                     Vec3(0, 1, 0),
                     90.0,
                     16.0 / 9.0)

{
}

Scene::Scene(std::shared_ptr<Hittable> object) : RTcamera(
                                                     Vec3(0, 0, 0),
                                                     Vec3(0, 0, -1),
                                                     Vec3(0, 1, 0),
                                                     90.0,
                                                     16.0 / 9.0)
{
    addObject(object);
}

void Scene::addObject(std::shared_ptr<Hittable> object)
{
    objects.push_back(object);
}

void Scene::setCamera(
    Vec3 lookFrom,
    Vec3 lookAt,
    Vec3 Up,
    double FOV,
    double aspectRatio)
{
    RTcamera = RayTracer::Camera(
        lookFrom,
        lookAt,
        Up,
        FOV,
        aspectRatio);
}

// Scene.cpp
RayTracer::Camera &Scene::getCamera()
{
    return RTcamera;
}

const RayTracer::Camera &Scene::getCamera() const
{
    return RTcamera;
}

RayTracer::Color Scene::getBackground() const
{
    return this->backgroundColor;
}

void Scene::setBackground(RayTracer::Color color)
{

    this->backgroundColor = color;
}

bool Scene::hit(const RayTracer::Ray &ray, Interval ray_t, HitRecord &rec) const

{
    HitRecord temp_rec;
    bool hitAnything = false;
    double closestSoFar = ray_t.max;

    for (const auto &object : objects)
    {
        if (object->hit(ray, Interval(ray_t.min, closestSoFar), temp_rec))
        {
            hitAnything = true;
            closestSoFar = temp_rec.t;
            rec = temp_rec;
        }
    }

    return hitAnything;
}