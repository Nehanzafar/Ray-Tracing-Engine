#pragma once
#ifndef COLOR_H
#define COLOR_H
#include "Math/Vec3.h"

namespace RayTracer
{
    class Color
    {
    public:
        double r, g, b;

        // Constructors
        Color();
        Color(double r, double g, double b);
        Color(const Vec3 &vec);
        // Arithmetic operators
        Color operator+(const Color &c) const;
        Color operator-(const Color &c) const;
        Color operator*(double t) const;
        Color operator*(const Color &c) const;
        Color operator/(double t) const;
        // Assignment operators
        Color &operator+=(const Color &c);
        Color &operator-=(const Color &c);
        Color &operator*=(double t);
        Color &operator/=(double t);

        bool operator==(RayTracer::Color color);

        // Color utilities
        void clamp();                            // Restricts RGB values to the range [0, 1].
        double brightness() const;               // Calculates the perceived brightness of the color.
        bool is_black() const;                   // Checks whether all RGB components are zero.
        Color gamma_correct(double gamma) const; // Applies gamma correction to the color.

        // Image output utilities: Converts color components to integer
        int to_int_r() const;
        int to_int_g() const;
        int to_int_b() const;

        // Static utility functions: Returns Color
        static Color black();
        static Color white();
        static Color red();
        static Color green();
        static Color blue();
    };
}

#endif