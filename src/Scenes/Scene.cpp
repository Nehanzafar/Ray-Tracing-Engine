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

    AABB box;
    if (object->boundingBox(box))
        boundedObjects.push_back(object);
    else
        unboundedObjects.push_back(object);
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


// hit ,find the closest object the ray hits.
//   BRUTE FORCE (useBVH = false, or no tree built): test every object, keep the closest.  ->  O(n) per ray
//   BVH (useBVH = true):
//     1. Ask the BVH tree for the closest bounded object.-> ~O(log n)
//     2. Test the planes one by one, but only for hits CLOSER than what the tree found (closestSoFar shrinks the interval).

bool Scene::hit(const RayTracer::Ray &ray, Interval ray_t, HitRecord &rec) const

{
    HitRecord temp_rec;
    bool hitAnything = false;
    double closestSoFar = ray_t.max;

    if (useBVH && bvhRoot)
    {
        // Step 1: the tree
        if (bvhRoot->hit(ray, ray_t, temp_rec))
        {
            hitAnything = true;
            closestSoFar = temp_rec.t;
            rec = temp_rec;
        }

        // Step 2: the planes
        for (const auto &object : unboundedObjects)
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

// ---------------------------------------------------------------------
// NEW: BVH control
// ---------------------------------------------------------------------
void Scene::setUseBVH(bool enabled)
{
    useBVH = enabled;
}

bool Scene::isUsingBVH() const
{
    return useBVH && bvhRoot != nullptr;
}

// Build the tree from the bounded objects. A scene with only planes
// has nothing to put in a tree, so bvhRoot stays nullptr.
void Scene::buildBVH()
{
    if (boundedObjects.empty())
    {
        bvhRoot = nullptr;
        return;
    }
    bvhRoot = std::make_shared<BVHNode>(boundedObjects);
}

// numbers for the report
size_t Scene::objectCount() const
{
    return objects.size();
}
size_t Scene::unboundedCount() const
{
    return unboundedObjects.size();
}
int Scene::bvhHeight() const
{
    return bvhRoot ? bvhRoot->height() : 0;
}
int Scene::bvhNodeCount() const
{
    return bvhRoot ? bvhRoot->nodeCount() : 0;
}