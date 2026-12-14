# Ray Tracing Engine

A JSON-driven 3D ray tracing engine written from scratch in C++17. Describe a scene in a JSON file, and the engine renders it in a live window and saves the result as an image. A Bounding Volume Hierarchy (BVH) keeps large scenes fast.

## Features

- **JSON scenes:** camera, background, objects, materials and render settings, with defaults for anything left out
- **Camera:** position, look-at, field of view, aspect ratio and depth-of-field blur
- **Shapes:** spheres, infinite planes and triangles (Möller–Trumbore intersection)
- **Materials:** diffuse (matte), metal (adjustable fuzz) and dielectric (glass with refraction)
- **BVH acceleration:** binary tree of bounding boxes; about O(log n) per ray instead of O(n), switchable with `"use_bvh"`
- **Anti-aliasing:** multiple samples per pixel, with gamma correction
- **Live preview:** the rendered image is shown in a raylib window
- **Image export:** saved automatically to `export/render_<date>_<time>.ppm`
- **Render statistics:** render time, object count, BVH height and node count printed to the console

## Dependencies

| Dependency | Version | Purpose | How you get it |
|---|---|---|---|
| C++17 compiler (MSVC) | Visual Studio 2026 with the **Desktop development with C++** workload | Builds the engine | Install manually |
| CMake | 4.2 or later | Build system | Install manually |
| Git | any | Used by CMake to download libraries | Install manually |
| [raylib](https://github.com/raysan5/raylib) | 5.5 | Window and image display | Downloaded automatically by CMake |
| [nlohmann/json](https://github.com/nlohmann/json) | 3.11.3 | Reading JSON scene files | Downloaded automatically by CMake |


## Build Instructions

### Prerequisites

- Visual Studio 2026
- Desktop development with C++ workload
- CMake 4.2 or later
- Git

### Configure the Project

Open a terminal in the project's root directory and run:

```powershell
cmake -S . -B build -G "Visual Studio 18 2026" -A x64
```

CMake automatically downloads and configures the required dependencies, including:

- **raylib** – Graphics and GUI
- **nlohmann/json** – JSON scene parsing

### Build the Project

**Release Build:**

```powershell
cmake --build build --config Release
```

**Debug Build:**

```powershell
cmake --build build --config Debug
```

### Run the Application

```powershell
.\build\src\Release\RayTracer.exe
```

### Open in Visual Studio

```powershell
start .\build\RayTracer.sln
```

### Clean Build

To remove previous build files and configure from scratch:

```powershell
Remove-Item -Recurse -Force build
cmake -S . -B build -G "Visual Studio 18 2026" -A x64
cmake --build build --config Release
```

## Scene file example

```json
{
  "camera": { "position": [0, 1, 3], "look_at": [0, 0, -3], "up": [0, 1, 0], "fov": 60, "aspect_ratio": 1.7778 },
  "backgroundColor": [0.5, 0.7, 1.0],
  "objects": [
    { "type": "sphere", "center": [0, 0, -3], "radius": 1,
      "material": { "type": "metal", "color": [0.8, 0.8, 0.9], "fuzz": 0.1 } },
    { "type": "plane", "point": [0, -1, 0], "normal": [0, 1, 0],
      "material": { "type": "diffuse", "color": [0.6, 0.6, 0.6] } },
    { "type": "triangle", "vertices": [[2, -1, -4], [4, -1, -4], [3, 1, -5]],
      "material": { "type": "dielectric", "refractive_index": 1.5 } }
  ],
  "render": { "samples_per_pixel": 32, "use_bvh": true }
}
```

More examples are in the `scenes/` folder.

## Project structure

```
include/   headers: Math, Core, Geometry, Materials, Acceleration, Parsing, Rendering
src/       implementation files, mirroring include/
scenes/    example scene files
DefaultValues.json   default camera and material
```

## Credits

The material model follows the approach of Peter Shirley's [*Ray Tracing in One Weekend*](https://raytracing.github.io/) series.