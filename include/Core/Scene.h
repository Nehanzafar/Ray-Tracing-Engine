#pragma once
#ifndef SCENE_H
#define SCENE_H
#include "Core/Hittable.h"
#include "RTConstants.h"
#include <vector>
#include "Core/Camera.h"
#include "Acceleration/BVH.h"
using namespace std;

class Scene
{
private:
    // different data type could be used here
    vector<shared_ptr<Hittable>> objects; // This is the list of the objects in the screen
    RayTracer::Camera RTcamera;
    RayTracer::Color backgroundColor;

    //objects WITHOUT a bounding box (infinite planes)They can't go into the BVH, so they are always tested directly.
    vector<shared_ptr<Hittable>> unboundedObjects;
    //objects WITH a bounding box (spheres, triangles). These are the objects the BVH is built from.
    vector<shared_ptr<Hittable>> boundedObjects;
    //root of the BVH tree (nullptr until buildBVH() is called)
    shared_ptr<BVHNode> bvhRoot;
    //true = use the BVH, false = brute force (for the benchmark)
    bool useBVH = true;

public:
    // Constructors to initialize the scene
    Scene();
    Scene(shared_ptr<Hittable> object);
    void addObject(shared_ptr<Hittable> object);
    void setBackground(RayTracer::Color color);
    RayTracer::Color getBackground() const;
    void setCamera(
        Vec3 lookFrom,
        Vec3 lookAt,
        Vec3 Up,
        double FOV,
        double aspectRatio);
    // Scene.h
    RayTracer::Camera &getCamera(); // non-const: parser can set samples, etc.
    const RayTracer::Camera &getCamera() const; // const: renderer can read from a const Scene
    bool hit(const RayTracer::Ray &ray, Interval ray_t, HitRecord &record) const;
    //BVH control
    void setUseBVH(bool enabled);
    bool isUsingBVH() const;
    // build the tree from all bounded objects. Call ONCE, after every object has been added (end of the parser).
    void buildBVH();
    //numbers for the report
    size_t objectCount() const;
    size_t unboundedCount() const;
    int bvhHeight() const;    // 0 if there is no tree
    int bvhNodeCount() const; // 0 if there is no tree
};

#endif