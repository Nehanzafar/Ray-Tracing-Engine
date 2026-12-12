#pragma once
#ifndef SCENE_H
#define SCENE_H
#include "Core/Hittable.h"
#include "RTConstants.h"
#include <vector>
#include "Core/Camera.h"

class Scene
{
private:
    // different data type could be used here
    std::vector<std::shared_ptr<Hittable>> objects; // This is the list of the objects in the screen
    RayTracer::Camera RTcamera;
    RayTracer::Color backgroundColor;

public:
    // Constructors to initialize the scene
    Scene();
    Scene(std::shared_ptr<Hittable> object);
    void addObject(std::shared_ptr<Hittable> object);
    void setBackground(RayTracer::Color color);
    RayTracer::Color getBackground() const;
    void setCamera(
        Vec3 lookFrom,
        Vec3 lookAt,
        Vec3 Up,
        double FOV,
        double aspectRatio);
    // Scene.h
    RayTracer::Camera &getCamera();             // non-const: parser can set samples, etc.
    const RayTracer::Camera &getCamera() const; // const: renderer can read from a const Scene
    bool hit(const RayTracer::Ray &ray, Interval ray_t, HitRecord &record) const;
};

#endif