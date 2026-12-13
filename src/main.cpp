#include "Rendering/Renderer.h"
#include "Rendering/Image.h"
#include <chrono>

#include "raylib.h"
#include <memory>

#include "Parsing/SceneParser.h"

#include <filesystem>
#include <iostream>
#include <algorithm>
#include <cstdint>
#include <fstream>
#include <stdexcept>

#include <vector>

#include <iomanip>
#include <sstream>

void savePpm(const std::vector<std::uint8_t> &pixels, int width, int height)
{
    const std::size_t expectedSize =
        static_cast<std::size_t>(width) * height * 4;

    if (width <= 0 || height <= 0 || pixels.size() != expectedSize)
    {
        throw std::invalid_argument("Invalid dimensions or RGBA pixel buffer size");
    }

    std::filesystem::create_directories("export");

    // Make the current time stamp the file name
    auto now = std::chrono::system_clock::now();
    std::time_t time = std::chrono::system_clock::to_time_t(now);

    std::tm localTime{};
    localtime_s(&localTime, &time); // MSVC / Windows

    std::ostringstream filename;
    filename << "export/render_"
             << std::put_time(&localTime, "%Y%m%d_%H%M%S")
             << ".ppm";
    std::filesystem::path outputPath = filename.str();
    std::ofstream out(outputPath, std::ios::binary);
    if (!out)
    {
        throw std::runtime_error("Could not open export/render.ppm");
    }

    out << "P6\n"
        << width << ' ' << height << "\n255\n";

    for (std::size_t i = 0; i < pixels.size(); i += 4)
    {
        out.write(reinterpret_cast<const char *>(pixels.data() + i), 3);
    }

    if (!out)
    {
        throw std::runtime_error("Could not open output file: " + outputPath.string());
    }

    std::cout << "Image successfully saved to " << outputPath.string() << endl;;
}

int main(int argc, char *argv[])
{
    try
    {
        const int width = 1600;
        const int height = 900;

        InitWindow(width, height, "Ray Tracing Engine");
        SetTargetFPS(60);
        RayTracer::ImageBuffer image(width, height);
        auto start = std::chrono::steady_clock::now();

        // Create an inital blank raylib texture
        Image blank = GenImageColor(width, height, BLACK);

        Texture2D texture = LoadTextureFromImage(blank);

        UnloadImage(blank);

        // Init Camera and scne

        Scene scene = SceneParser::load(argv[1]);

        // Init the renderer
        Renderer renderer;

        // Time ONLY the render, so the BVH on/off comparison is fair (window and texture setup above are not part of it).
        start = std::chrono::steady_clock::now();
        renderer.render(scene, image);
        auto end = std::chrono::steady_clock::now();

        std::cout << "Objects: " << scene.objectCount()
                  << " (" << scene.unboundedCount() << " planes outside the BVH)\n";
        std::cout << "BVH: " << (scene.isUsingBVH() ? "ON" : "OFF")
                  << ", height " << scene.bvhHeight()
                  << ", nodes " << scene.bvhNodeCount() << "\n";

        double seconds = std::chrono::duration<double>(end - start).count();
        int hours = static_cast<int>(seconds / 3600);
        int minutes = static_cast<int>(seconds / 60) % 60;
        double remainingSeconds = std::fmod(seconds, 60.0);
        std::cout << "************************************************\n";
        std::cout << "The Processing time for your image was: \n";
        std::cout << "Time Taken: " << hours << " hours, "
                  << minutes << " minutes, "
                  << remainingSeconds << " seconds\n";
        std::cout << "************************************************\n";

        while (!WindowShouldClose())
        {
            // upload rendered pixels to the GPU
            UpdateTexture(texture, image.getData());
            BeginDrawing();
            ClearBackground(BLACK);

            DrawTexture(texture, 0, 0, WHITE);

            DrawFPS(10, 10);

            EndDrawing();
        }

        // UploadTexture(texture);
        CloseWindow();

        savePpm(image.pixels, image.getWidth(), image.getHeight());
    }
    catch (const std::exception &e)
    {
        std::cerr << "Application Error: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}