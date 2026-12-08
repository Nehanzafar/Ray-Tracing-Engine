#pragma once
#ifndef RENDERER_H
#define RENDERER_H

#include "Rendering/Image.h"
#include "Core/Camera.h"
#include "Core/Scene.h"
#include "Math/Color.h"

class Renderer
{
public:
    void render(
        const Scene &scene,
        const RayTracer::Camera &camera,
        RayTracer::ImageBuffer &image);

private:
    RayTracer::Color traceRay(const RayTracer::Ray &ray, const Scene &scene);
};

#endif