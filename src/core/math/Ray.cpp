#include "Ray.h"
using namespace std;

Ray::Ray(const Vec3& origin, const Vec3& direction)
: origin(origin), direction(direction) {}

Vec3 Ray::getOrigin() const{
    return origin;
}

Vec3 Ray::getOrigin() const{
    return direction;
}

Vec3 Ray::at(double t) const {
    return origin + t * direction;
}