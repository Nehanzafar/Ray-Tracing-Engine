#pragma once
#ifndef CAMERA_H
#define CAMERA_H
#include "RTConstants.h"

namespace RayTracer
{

    class Camera
    {
    private:
        Vec3 origin;
        Vec3 horizontal;
        Vec3 vertical;
        Vec3 lowerLeftCorner;
        double pixel_samples_scale;

        int imageHeight;
        int imageWidth;
        int max_depth = 10;

        // Defocus disk radius
        Vec3 defocus_disk_u;
        Vec3 defocus_disk_v;

    public:
        int samples_per_pixel = 5;
        double defocus_angle = 0;
        double focus_dist = 10;

        Camera(
            const Vec3 &lookFrom,
            const Vec3 &lookAt,
            const Vec3 &up,
            double verticalFov,
            double aspectRatio);
        Ray getRay(double u, double v) const;
        Vec3 sample_square() const;

        void setImageHeight(int imageHeight);
        void setImageWidth(int imageWidth);

        void setMaxDepth(int num);
        int getMaxDepth();

        Vec3 defocus_disk_sample() const;
    };
}

#endif