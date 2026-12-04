#include <iostream>
#include "Rendering/Renderer.h"
#include "Rendering/Image.h"
#include "raylib.h"

int main()
{
    const int width = 800;
    const int height = 450;

    InitWindow(width, height, "Ray Tracing Engine");
    SetTargetFPS(60);
    RayTracer::ImageBuffer image(width, height);

    // Create an inital blank raylib texture
    Image blank = GenImageColor(width, height, BLACK);

    Texture2D texture = LoadTextureFromImage(blank);

    UnloadImage(blank);

    // Init Camera and scne
    RayTracer::Camera camera(
        Vec3(0, 0, 0),
        Vec3(0, 0, -1),
        Vec3(0, 1, 0),
        90.0,
        16.0 / 9.0);
    Scene scene;

    // Init the renderer
    Renderer renderer;
    renderer.render(scene, camera, image);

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