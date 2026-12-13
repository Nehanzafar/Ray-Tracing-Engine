#include "Acceleration/BVH.h"
#include <iostream>
#include <algorithm> // std::nth_element, std::max
#include <stdexcept> // std::invalid_argument
using namespace std;

namespace
{
    // Bounding box of one object (throws if it has none, e.g. a plane)
    AABB boxOf(const std::shared_ptr<Hittable> &object)
    {
        AABB box;
        if (!object->boundingBox(box))
        {
            throw std::invalid_argument("BVH: object has no bounding box (planes must stay outside the BVH)");
        }
        return box;
    }
    // One component of a Vec3 by axis number: 0 = x, 1 = y, 2 = z
    double component(const Vec3 &v, int axis)
    {
        if (axis == 0)      return v.x;
        if (axis == 1)      return v.y;
        return v.z;
    }
}

// Public constructor: copies the list (the build reorders it) and builds the tree over all of it
BVHNode::BVHNode(vector<shared_ptr<Hittable>> objects)
{
    if (objects.empty())
    {
        throw invalid_argument("BVH: cannot build a tree with no objects");
    }
    build(objects, 0, objects.size());
}

// Private constructor used by the recursion
BVHNode::BVHNode(vector<shared_ptr<Hittable>> &objects, size_t start, size_t end)
{
    build(objects, start, end);
}

// build - recursive top-down construction for objects[start, end)
//   Base cases (leaves):
//     1 object  -> left = that object, right = nullptr
//     2 objects -> left = first,       right = second
//
//   Recursive case (3 or more objects):
//     1. Box around the CENTRES of all objects in the range.
//     2. Split axis = the axis that box is longest along
//        (objects are most spread out that way, so the split separates them best).
//     3. Partition around the median centre on that axis with nth_element: after it, everything left of `mid` has a smaller centre and everything right has a bigger one.
//        This is quickselect: O(n) on average, cheaper than a full sort.
//     4. Recurse: left child = [start, mid), right child = [mid, end).
//        Splitting at the median keeps the tree balanced, so its height is about log2(n).
//   Finally: this node's box = union of the two children's boxes.
//   Cost: each level of the tree does O(n) work in total, and there are about log2(n) levels -> O(n log n) to build.

void BVHNode::build(vector<shared_ptr<Hittable>> &objects, size_t start, size_t end)
{
    const size_t count = end - start;
    if (count == 1)
    {
        left_ = objects[start];
        right_ = nullptr;
        box_ = boxOf(left_);
        return;
    }
    if (count == 2)
    {
        left_ = objects[start];
        right_ = objects[start + 1];
        box_ = AABB(boxOf(left_), boxOf(right_));
        return;
    }

    // Step 1: box around the centres
    AABB centroidBounds;
    for (size_t i = start; i < end; i++)
    {
        const Vec3 c = boxOf(objects[i]).centroid();
        centroidBounds = AABB(centroidBounds, AABB(c, c));
    }

    // Step 2: split along the longest axis
    const int axis = centroidBounds.longestAxis();

    // Step 3: median partition
    const size_t mid = start + count / 2;
    nth_element(
        objects.begin() + start,
        objects.begin() + mid,
        objects.begin() + end,
        [axis](const shared_ptr<Hittable> &a, const shared_ptr<Hittable> &b)
        {
            return component(boxOf(a).centroid(), axis) < component(boxOf(b).centroid(), axis);
        });

    // Step 4: recurse on both halves
    left_ = shared_ptr<BVHNode>(new BVHNode(objects, start, mid));
    right_ = shared_ptr<BVHNode>(new BVHNode(objects, mid, end));

    box_ = AABB(boxOf(left_), boxOf(right_));
}

// =====================================================================
// hit - recursive traversal
//
//   1. Test the ray against this node's box.
//      Miss -> return false straight away. Nothing below this node can
//      be hit, so the whole subtree is skipped (this is where the speed
//      comes from).
//   2. Hit -> ask the left child.
//   3. Ask the right child, but only for hits CLOSER than what the left
//      child found (t_max = left hit's t). That way the record always
//      keeps the nearest hit, and far-away work is cut short.
//   4. Return true if either child was hit.
//
//   Children are Hittables, so step 2 and 3 either recurse into another
//   BVHNode or run a real shape's intersection test at the bottom.
// =====================================================================
bool BVHNode::hit(const RayTracer::Ray &ray, Interval ray_t, HitRecord &record) const{
    if (!box_.hit(ray, ray_t))
    {
        return false;
    }
    const bool hitLeft = left_->hit(ray, ray_t, record);
    bool hitRight = false;
    if (right_)
    {
        const double tMax = hitLeft ? record.t : ray_t.max;
        hitRight = right_->hit(ray, Interval(ray_t.min, tMax), record);
    }
    return hitLeft || hitRight;
}

bool BVHNode::boundingBox(AABB &outBox) const
{
    outBox = box_;
    return true;
}

// Statistics dynamic_pointer_cast checks whether a child is another BVHNode (an inner node) or a shape (the bottom of the tree).
int BVHNode::height() const
{
    int leftHeight = 0;
    int rightHeight = 0;
    if (auto node = dynamic_pointer_cast<BVHNode>(left_))
        leftHeight = node->height();
    if (auto node = dynamic_pointer_cast<BVHNode>(right_))
        rightHeight = node->height();
    return 1 + max(leftHeight, rightHeight);
}

int BVHNode::nodeCount() const
{
    int count = 1;
    if (auto node = dynamic_pointer_cast<BVHNode>(left_))
        count += node->nodeCount();
    if (auto node = dynamic_pointer_cast<BVHNode>(right_))
        count += node->nodeCount();
    return count;
}