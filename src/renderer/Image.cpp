#include "Rendering/Image.h"

RayTracer::ImageBuffer::ImageBuffer(int width, int height) : width(width), height(height), pixels(width * height * 4, 0) {}

void RayTracer::ImageBuffer::setPixel(
    int x, int y,
    uint8_t r, uint8_t g, uint8_t b, uint8_t a)
{
    int index = (y * width + x) * 4;

    pixels[index] = r;
    pixels[index + 1] = g;
    pixels[index + 2] = b;
    pixels[index + 3] = a;
}

const uint8_t *RayTracer::ImageBuffer::getData() const
{
    return pixels.data();
}

int RayTracer::ImageBuffer::getWidth() const
{
    return width;
}

int RayTracer::ImageBuffer::getHeight() const
{
    return height;
}