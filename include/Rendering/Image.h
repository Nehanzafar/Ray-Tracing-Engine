#include <vector>
#ifndef IMAGE_H
#define IMAGE_H

namespace RayTracer
{

    class ImageBuffer
    {
    private:
        int width;
        int height;
        std::vector<uint8_t> pixels;

    public:
        ImageBuffer(int width, int height);
        void setPixel(int x, int y, uint8_t r, uint8_t g, uint8_t b, uint8_t a = 255);

        // Getter functions
        const uint8_t *getData() const;
        int getWidth() const;
        int getHeight() const;
    };
}

#endif