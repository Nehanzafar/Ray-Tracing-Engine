#include "Rendering/Renderer.h"
#include "Rendering/Image.h"
#include <chrono>

#include "raylib.h"
#include <memory>

#include "Parsing/SceneParser.h"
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


        // ... render the full frame at a small spp, e.g. 4 ...

        // Create an inital blank raylib texture
        Image blank = GenImageColor(width, height, BLACK);

        Texture2D texture = LoadTextureFromImage(blank);

        UnloadImage(blank);

        // Init Camera and scne

        Scene scene = SceneParser::load(argv[1]);

        // Init the renderer
        Renderer renderer;

        renderer.render(scene, image);
        auto end = std::chrono::steady_clock::now();
        double seconds = std::chrono::duration<double>(end - start).count();

        int testSpp = 4 ;
        double perSample = seconds / testSpp; // seconds per sample, whole frame

        for (int spp : {4, 16, 64, 256, 500})
            std::cout << spp << " spp -> ~" << perSample * spp << " s\n";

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
    }
    catch (const std::exception &e)
    {
        std::cerr << "Application Error: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}