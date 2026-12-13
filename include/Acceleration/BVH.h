#pragma once
#ifndef BVH_H
#define BVH_H

#include "Core/Hittable.h"
#include "Acceleration/AABB.h"

#include <memory>
#include <vector>
using namespace std;
// BVHNode - one node of a Bounding Volume Hierarchy (a binary tree)
//   Every node stores:
//     box    = a bounding box around EVERYTHING below this node
//     left   = left child  (another BVHNode, or a shape at the bottom)
//     right  = right child (another BVHNode, a shape, or nullptr)
//
//   Because BVHNode is itself a Hittable, a child can be either a node
//   or a real shape, and the Scene can treat the whole tree as one
//   object: scene calls root->hit(...) exactly like sphere->hit(...).
//
//   Example with 4 spheres A B C D:
//
//                  [box ABCD]
//                  /        \    .
//            [box AB]      [box CD]
//             /   \        /   \  .
//            A     B       C     D
//
//   A ray that misses [box CD] never tests C or D.
//
// Build:     O(n log n)  (split at the median, recurse on both halves)
// Query:     about O(log n) per ray for well-spread scenes, instead of O(n)
class BVHNode : public Hittable
{
private:
    // Builds the subtree for objects[start, end).
    // Used by the public constructor and by the recursion.
    BVHNode(vector<shared_ptr<Hittable>> &objects, size_t start, size_t end);
    void build(vector<shared_ptr<Hittable>> &objects, size_t start, size_t end);
    shared_ptr<Hittable> left_;
    shared_ptr<Hittable> right_; // nullptr when this node holds one object
    AABB box_;
public:
    // Builds the whole tree from a list of BOUNDED objects (no planes).
    // Throws if the list is empty or an object has no bounding box.
    explicit BVHNode(vector<shared_ptr<Hittable>> objects);

    // Recursive traversal 
    bool hit(const RayTracer::Ray &ray, Interval ray_t, HitRecord &record) const override;
    // A node's box is the box around all its children
    bool boundingBox(AABB &outBox) const;
    // Tree statistics 
    int height() const;    // levels in the tree (a single leaf = 1)
    int nodeCount() const; // number of BVHNode objects in the tree
};

#endif