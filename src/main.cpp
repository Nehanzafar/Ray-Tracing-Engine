#include "Rendering/Renderer.h"
#include "Rendering/Image.h"
#include "Geometry/Sphere.h"
#include "Materials/Material.h"
#include "raylib.h"
#include <memory>

int main(int argc, char *argv[])
{
    const int width = 1600;
    const int height = 900;

    InitWindow(width, height, "Ray Tracing Engine");
    SetTargetFPS(60);
    RayTracer::ImageBuffer image(width, height);

    // Create an inital blank raylib texture
    Image blank = GenImageColor(width, height, BLACK);

    Texture2D texture = LoadTextureFromImage(blank);

    UnloadImage(blank);

    // Init Camera and scne

    Scene scene;
    scene.setCamera(Vec3(0, 0, 0),
                    Vec3(0, 0, -1),
                    Vec3(0, 1, 0),
                    90.0,
                    16.0 / 9.0);

    // Init the renderer
    Renderer renderer;

    // Add the objects
    scene.addObject(
        std::make_shared<Sphere>(Vec3(0, 0, -1), 0.5, &RayTracer::Material()));

    scene.addObject(
        std::make_shared<Sphere>(Vec3(0, -100.5, -1), 100, &RayTracer::Material()));

    renderer.render(scene, image);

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