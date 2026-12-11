#include <iostream>
#include "Math/Color.h"
#include <stdexcept>
#include <algorithm>
#include <cmath>

// Default Constructor
RayTracer::Color::Color() : r(0.0), g(0.0), b(0.0) {}

// Parameterized Constructor
RayTracer::Color::Color(double r, double g, double b) : r(r), g(g), b(b) {}

RayTracer::Color::Color(const Vec3 &vec) : r(vec.x), b(vec.y), g(vec.z) {}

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

bool RayTracer::Color::operator==(RayTracer::Color color)
{
    if (this->r == color.r && this->g == color.g && this->b == color.b)
        return true;
    return false;
}

// Color Utilities
void RayTracer::Color::clamp()
{ // restricts a value to a specified range, it keeps RGB components between 0.0 and 1.0.
    if (r < 0.0)
        r = 0.0;
    if (r > 1.0)
        r = 1.0;

    if (g < 0.0)
        g = 0.0;
    if (g > 1.0)
        g = 1.0;

    if (b < 0.0)
        b = 0.0;
    if (b > 1.0)
        b = 1.0;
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
    if (gamma <= 0.0)
    {
        throw std::invalid_argument("Gamma must be greater than zero!");
    }
    // Applying Gamma corrections
    //  Formula: C_corrected = C^(1/gamma)
    //  C = Original RGB component.
    //  gamma = Gamma value.
    //  1/gamma = Reciprocal of gamma.
    //  C_corrected = New gamma-corrected component.
    return RayTracer::Color(
        pow(std::max(0.0, r), 1.0 / gamma), // Red:
        pow(std::max(0.0, g), 1.0 / gamma), // Green:
        pow(std::max(0.0, b), 1.0 / gamma)  // Blue:
    );
}

// Image Output Utilities
int RayTracer::Color::to_int_r() const
{
    RayTracer::Color temp = *this;
    temp.clamp();
    return static_cast<int>(std::round(temp.r * 255));
}
int RayTracer::Color::to_int_g() const
{
    RayTracer::Color temp = *this;
    temp.clamp();
    return static_cast<int>(std::round(temp.g * 255));
}
int RayTracer::Color::to_int_b() const
{
    RayTracer::Color temp = *this;
    temp.clamp();
    return static_cast<int>(std::round(temp.b * 255));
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