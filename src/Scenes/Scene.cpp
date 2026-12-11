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

RayTracer::Camera Scene::getCamera() const
{
    return this->RTcamera;
}

void Scene::setBackground(RayTracer::Color color)
{
    this->backgroundColor = color;
}

bool Scene::hit(const RayTracer::Ray &ray, double tmin, double tmax, HitRecord &rec) const

{
    HitRecord temp_rec;
    bool hitAnything = false;
    double closestSoFar = tmax;

    for (const auto &object : objects)
    {
        if (object->hit(ray, tmin, closestSoFar, temp_rec))
        {
            hitAnything = true;
            closestSoFar = temp_rec.t;
            rec = temp_rec;
        }
    }

    return hitAnything;
}