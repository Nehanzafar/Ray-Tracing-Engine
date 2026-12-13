#pragma once
#ifndef INTERVAL_H
#define INTERVAL_H
#include "RTConstants.h"

class Interval
{
public:
    double min, max;
    Interval() : min(+infinity), max(-infinity){};
    Interval(double min, double max) : min(min), max(max){};

    double size() const;

    bool contains(double x) const;
    bool surrounds(double x) const;
    // static const Interval empty, universe;
};

// const Interval Interval::empty = Interval(+infinity, -infinity);
// const Interval Interval::universe = Interval(+infinity, -infinity);

#endif