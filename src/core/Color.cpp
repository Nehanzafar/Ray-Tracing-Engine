#include <iostream>
#include "Color.h"
#include <stdexcept>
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
void Color::clamp() {
}

double Color::brightness() const {
    return 0.2126 * r + 0.7152 * g + 0.0722 * b;
}

bool Color::is_black() const {
    return (r == 0.0 && g == 0.0 && b == 0.0);
}

Color Color::gamma_correct(double gamma) const {

}

// Image Output Utilities

int Color::to_int_r() const {
}

int Color::to_int_g() const {
}

int Color::to_int_b() const {
}

// Static Utility Functions
Color Color::black() { return Color(0.0, 0.0, 0.0);}
Color Color::white() { return Color(1.0, 1.0, 1.0);}
Color Color::red() { return Color(1.0, 0.0, 0.0);}
Color Color::green() { return Color(0.0, 1.0, 0.0);}
Color Color::blue() { return Color(0.0, 0.0, 1.0);
}