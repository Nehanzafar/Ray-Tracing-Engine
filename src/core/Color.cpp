#include <iostream>
#include "Color.h"
#include <stdexcept>
#include <algorithm>
#include <cmath>
using namespace std;

// Default Constructor
Color::Color() : r(0.0), g(0.0), b(0.0) {}

// Parameterized Constructor
Color::Color(double r, double g, double b): r(r), g(g), b(b) {}

// Arithmetic Operators
// Addition
Color Color::operator+(const Color& c) const {
    return Color(r + c.r, g + c.g, b + c.b);
}
// Subtraction
Color Color::operator-(const Color& c) const {
    return Color(r - c.r, g - c.g, b - c.b);
}
// Scalar Multiplication
Color Color::operator*(double t) const {
    return Color(r * t, g * t, b * t);
}
// Component-wise Multiplication
Color Color::operator*(const Color& c) const {
    return Color(r * c.r, g * c.g, b * c.b);
}
// Division
Color Color::operator/(double t) const {
    if (t == 0.0) {
        throw invalid_argument("Division by zero");
    }
    return Color(r / t, g / t, b / t);
}
// Assignment Operators
Color& Color::operator+=(const Color& c) {
    *this = *this + c;
    return *this;
}
Color& Color::operator-=(const Color& c) {
    *this = *this - c;
    return *this;
}
Color& Color::operator*=(double t) {
    *this = *this * t;
    return *this;
}
Color& Color::operator/=(double t) {
    *this = *this / t;
    return *this;
}


// Color Utilities
void Color::clamp() {//restricts a value to a specified range, it keeps RGB components between 0.0 and 1.0.
    if (r < 0.0) r = 0.0;
    if (r > 1.0) r = 1.0;

    if (g < 0.0) g = 0.0;
    if (g > 1.0) g = 1.0;

    if (b < 0.0) b = 0.0;
    if (b > 1.0) b = 1.0;
}

double Color::brightness() const {
    return 0.2126 * r + 0.7152 * g + 0.0722 * b;
}

bool Color::is_black() const {
    return (r == 0.0 && g == 0.0 && b == 0.0);
}

Color Color::gamma_correct(double gamma) const {
    if (gamma <= 0.0) {
        throw invalid_argument("Gamma must be greater than zero!");
    }
    //Applying Gamma corrections
    // Formula: C_corrected = C^(1/gamma)
    // C = Original RGB component.
    // gamma = Gamma value.
    // 1/gamma = Reciprocal of gamma.
    // C_corrected = New gamma-corrected component.
    return Color(
        pow(max(0.0, r), 1.0 / gamma), // Red:
        pow(max(0.0, g), 1.0 / gamma), // Green:
        pow(max(0.0, b), 1.0 / gamma)  // Blue:
    );
}

// Image Output Utilities
int Color::to_int_r() const {
    Color temp = *this;
    temp.clamp();
    return static_cast<int>(std::round(temp.r * 255));
}
int Color::to_int_g() const {
    Color temp = *this;
    temp.clamp();
    return static_cast<int>(std::round(temp.g * 255));
}
int Color::to_int_b() const {
    Color temp = *this;
    temp.clamp();
    return static_cast<int>(std::round(temp.b * 255));
}

// Static Utility Functions
Color Color::black() { return Color(0.0, 0.0, 0.0);}
Color Color::white() { return Color(1.0, 1.0, 1.0);}
Color Color::red() { return Color(1.0, 0.0, 0.0);}
Color Color::green() { return Color(0.0, 1.0, 0.0);}
Color Color::blue() { return Color(0.0, 0.0, 1.0);
}