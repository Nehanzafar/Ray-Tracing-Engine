#pragma once
#ifndef RTCONSTANTS_H
#define RTCONSTANTS_H

// use this file instead of so many random imports
#include <cmath>
#include <iostream>
#include <limits>
#include <memory>
#include <random>
// C++ Std Usings

using std::make_shared;
using std::shared_ptr;

// Constants

const double infinity = std::numeric_limits<double>::infinity();
const double pi = 3.1415926535897932385;

// Utility Functions

inline double degrees_to_radians(double degrees)
{
    return degrees * pi / 180.0;
}

// used for anti aliasing
inline double random_double()
{
    static std::uniform_real_distribution<double> distribution(0.0, 1.0);
    static std::mt19937 gen(std::random_device{}());
    return distribution(gen);
}

inline double random_double(double min, double max)
{
    // returns a random real in [max, min)
    return min + (max - min * random_double());
}

// Common Headers

#include "Math/Color.h"
#include "Core/Ray.h"
#include "Math/Vec3.h"
#include "Math/Interval.h"
#endif