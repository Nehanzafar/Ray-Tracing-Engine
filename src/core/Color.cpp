#include <iostream>
#include "Math/Color.h"
#include <stdexcept>
#include <cmath>

// Default Constructor
RayTracer::Color::Color() : r(0.0), g(0.0), b(0.0) {}

// Parameterized Constructor
RayTracer::Color::Color(double r, double g, double b) : r(r), g(g), b(b) {}

// Arithmetic Operators
// Addition
RayTracer::Color RayTracer::Color::operator+(const Color &c) const
{
    return RayTracer::Color(r + c.r, g + c.g, b + c.b);
}
// Subtraction
RayTracer::Color RayTracer::Color::operator-(const RayTracer::Color &c) const
{
    return RayTracer::Color(r - c.r, g - c.g, b - c.b);
}
// Scalar Multiplication
RayTracer::Color RayTracer::Color::operator*(double t) const
{
    return RayTracer::Color(r * t, g * t, b * t);
}
// Component-wise Multiplication
RayTracer::Color RayTracer::Color::operator*(const RayTracer::Color &c) const
{
    return RayTracer::Color(r * c.r, g * c.g, b * c.b);
}
// Division
RayTracer::Color RayTracer::Color::operator/(double t) const
{
    if (t == 0.0)
    {
        throw std::invalid_argument("Division by zero");
    }
    return RayTracer::Color(r / t, g / t, b / t);
}
// Assignment Operators
RayTracer::Color &RayTracer::Color::operator+=(const Color &c)
{
    *this = *this + c;
    return *this;
}
RayTracer::Color &RayTracer::Color::operator-=(const RayTracer::Color &c)
{
    *this = *this - c;
    return *this;
}
RayTracer::Color &RayTracer::Color::operator*=(double t)
{
    *this = *this * t;
    return *this;
}
RayTracer::Color &RayTracer::Color::operator/=(double t)
{
    *this = *this / t;
    return *this;
}

// Color Utilities
void RayTracer::Color::clamp()
{
}

double RayTracer::Color::brightness() const
{
    return 0.2126 * r + 0.7152 * g + 0.0722 * b;
}

bool RayTracer::Color::is_black() const
{
    return (r == 0.0 && g == 0.0 && b == 0.0);
}

RayTracer::Color RayTracer::Color::gamma_correct(double gamma) const
{
    return RayTracer::Color();
}

// Image Output Utilities

// not implemneted
int RayTracer::Color::to_int_r() const
{
    return -1;
}

int RayTracer::Color::to_int_g() const
{
    return -1;
}

int RayTracer::Color::to_int_b() const
{
    return -1;
}

// Static Utility Functions
RayTracer::Color RayTracer::Color::black() { return RayTracer::Color(0.0, 0.0, 0.0); }
RayTracer::Color RayTracer::Color::white() { return RayTracer::Color(1.0, 1.0, 1.0); }
RayTracer::Color RayTracer::Color::red() { return RayTracer::Color(1.0, 0.0, 0.0); }
RayTracer::Color RayTracer::Color::green() { return RayTracer::Color(0.0, 1.0, 0.0); }
RayTracer::Color RayTracer::Color::blue()
{
    return Color(0.0, 0.0, 1.0);
}