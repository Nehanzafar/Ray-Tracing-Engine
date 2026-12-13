#include "math/Interval.h"

double Interval::size() const
{
    return max - min;
}

bool Interval::contains(double x) const
{
    return min <= x && x <= max;
}

bool Interval::surrounds(double x) const
{
    return min < x && x < max;
}