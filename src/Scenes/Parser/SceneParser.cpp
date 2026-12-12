#include "Parsing/SceneParser.h"
#include <stdexcept>
#include <fstream>
#include <memory>

#include <nlohmann/json.hpp>
using json = nlohmann::json;

// Import Geometeries
#include <memory>
#include "Geometry/Sphere.h"
#include "Geometry/Plane.h"
#include "Geometry/Triangle.h"

// Import Materials
#include "Materials/Diffuse.h"
#include "Materials/Metal.h"
#include "Materials/Dielectric.h"

Scene SceneParser::load(const string &JSONFILE)
{
    std::fstream jsonfile(JSONFILE);
    if (!jsonfile.is_open())
        throw std::invalid_argument("File not found!");

    json config = json::parse(jsonfile);

    // open the default values file
    std::fstream defaultFile("DefaultValues.json");
    if (!jsonfile.is_open())
        throw std::invalid_argument("Default File not found!");

    json defaultVals = json::parse(defaultFile);

    Scene scene;

    // need to add input validation
    // set the camera
    if (config.contains("camera"))
    {

        json camera = config["camera"];
        scene.setCamera(
            Vec3(camera["position"][0], camera["position"][1], camera["position"][2]),
            Vec3(camera["look_at"][0], camera["look_at"][1], camera["look_at"][2]),
            Vec3(camera["up"][0], camera["up"][1], camera["up"][2]),

            camera["fov"],
            camera["aspect_ratio"]);
    }
    else
    {
        json camera = defaultVals["camera"];
        scene.setCamera(
            Vec3(camera["position"][0], camera["position"][1], camera["position"][2]),
            Vec3(camera["look_at"][0], camera["look_at"][1], camera["look_at"][2]),
            Vec3(camera["up"][0], camera["up"][1], camera["up"][2]),

            camera["fov"],
            camera["aspect_ratio"]);
    }

    if (config.contains("backgroundColor"))
    {
        scene.setBackground(RayTracer::Color(config["backgroundColor"][0], config["backgroundColor"][1], config["backgroundColor"][2]));
    }

    if (config.contains("objects"))
    {
        json objects = config["objects"];
        for (auto object : objects)
        {
            if (object["type"] == "sphere")
            {
                std::shared_ptr<RayTracer::Material> material;

                if (object.contains("material"))
                {
                    json materialJson = object["material"];

                    if (materialJson["type"] == "diffuse")
                    {
                        material = std::make_shared<RayTracer::Diffuse>(
                            RayTracer::Color(
                                materialJson["color"][0],
                                materialJson["color"][1],
                                materialJson["color"][2]));
                    }
                    else if (materialJson["type"] == "metal")
                    {
                        material = std::make_shared<RayTracer::Metal>(
                            RayTracer::Color(
                                materialJson["color"][0],
                                materialJson["color"][1],
                                materialJson["color"][2]),
                            materialJson["fuzz"]);
                    }
                    else if (materialJson["type"] == "dielectric")
                    {
                        // material = std::make_shared<RayTracer::Dielectric>(
                        //     /* dielectric constructor arguments */
                        // );
                    }
                }
                else
                {
                    json materialJson = defaultVals["material"];

                    if (materialJson["type"] == "diffuse")
                    {
                        material = std::make_shared<RayTracer::Diffuse>(
                            RayTracer::Color(
                                materialJson["color"][0],
                                materialJson["color"][1],
                                materialJson["color"][2]));
                    }
                    else if (materialJson["type"] == "metal")
                    {
                        material = std::make_shared<RayTracer::Metal>(
                            RayTracer::Color(
                                materialJson["color"][0],
                                materialJson["color"][1],
                                materialJson["color"][2]),
                            materialJson["fuzz"]);
                    }
                    else if (materialJson["type"] == "dielectric")
                    {
                        // material = std::make_shared<RayTracer::Dielectric>(
                        //     /* dielectric constructor arguments */
                        // );
                    }
                }

                scene.addObject(
                    std::make_shared<Sphere>(
                        Vec3(object["center"][0],
                             object["center"][1],
                             object["center"][2]),
                        object["radius"],
                        material));
            }

            else if (object["type"] == "triangle")
            {
                std::shared_ptr<RayTracer::Material> material;

                if (object.contains("material"))
                {
                    json materialJson = object["material"];

                    if (materialJson["type"] == "diffuse")
                    {
                        material = std::make_shared<RayTracer::Diffuse>(
                            RayTracer::Color(
                                materialJson["color"][0],
                                materialJson["color"][1],
                                materialJson["color"][2]));
                    }
                    else if (materialJson["type"] == "metal")
                    {
                        material = std::make_shared<RayTracer::Metal>(
                            RayTracer::Color(
                                materialJson["color"][0],
                                materialJson["color"][1],
                                materialJson["color"][2]),
                            materialJson["fuzz"] // add input validation for this and normal fuzz factor of 1.0
                        );
                    }
                    else if (materialJson["type"] == "dielectric")
                    {
                        // material = std::make_shared<RayTracer::Dielectric>(
                        //     /* dielectric constructor arguments */
                        // );
                    }
                }
                else
                {
                    json materialJson = defaultVals["material"];

                    if (materialJson["type"] == "diffuse")
                    {
                        material = std::make_shared<RayTracer::Diffuse>(
                            RayTracer::Color(
                                materialJson["color"][0],
                                materialJson["color"][1],
                                materialJson["color"][2]));
                    }
                    else if (materialJson["type"] == "metal")
                    {
                        material = std::make_shared<RayTracer::Metal>(
                            RayTracer::Color(
                                materialJson["color"][0],
                                materialJson["color"][1],
                                materialJson["color"][2]),
                            materialJson["fuzz"]);
                    }
                    else if (materialJson["type"] == "dielectric")
                    {
                        // material = std::make_shared<RayTracer::Dielectric>(
                        //     /* dielectric constructor arguments */
                        // );
                    }
                }

                scene.addObject(
                    std::make_shared<Triangle>(
                        Vec3(object["vertices"][0][0],
                             object["vertices"][0][1],
                             object["vertices"][0][2]),
                        Vec3(object["vertices"][1][0],
                             object["vertices"][1][1],
                             object["vertices"][1][2]),
                        Vec3(object["vertices"][2][0],
                             object["vertices"][2][1],
                             object["vertices"][2][2]),
                        material));
            }
            else if (object["type"] == "plane")
            {
                std::shared_ptr<RayTracer::Material> material;

                if (object.contains("material"))
                {
                    json materialJson = object["material"];

                    if (materialJson["type"] == "diffuse")
                    {
                        material = std::make_shared<RayTracer::Diffuse>(
                            RayTracer::Color(
                                materialJson["color"][0],
                                materialJson["color"][1],
                                materialJson["color"][2]));
                    }
                    else if (materialJson["type"] == "metal")
                    {
                        material = std::make_shared<RayTracer::Metal>(
                            RayTracer::Color(
                                materialJson["color"][0],
                                materialJson["color"][1],
                                materialJson["color"][2]),
                            materialJson["fuzz"]);
                    }
                    else if (materialJson["type"] == "dielectric")
                    {
                        // material = std::make_shared<RayTracer::Dielectric>(
                        //     /* dielectric constructor arguments */
                        // );
                    }
                }
                else
                {
                    json materialJson = defaultVals["material"];

                    if (materialJson["type"] == "diffuse")
                    {
                        material = std::make_shared<RayTracer::Diffuse>(
                            RayTracer::Color(
                                materialJson["color"][0],
                                materialJson["color"][1],
                                materialJson["color"][2]));
                    }
                    else if (materialJson["type"] == "metal")
                    {
                        material = std::make_shared<RayTracer::Metal>(
                            RayTracer::Color(
                                materialJson["color"][0],
                                materialJson["color"][1],
                                materialJson["color"][2]),
                            materialJson["fuzz"]);
                    }
                    else if (materialJson["type"] == "dielectric")
                    {
                        // material = std::make_shared<RayTracer::Dielectric>(
                        //     /* dielectric constructor arguments */
                        // );
                    }
                }

                scene.addObject(
                    std::make_shared<Plane>(
                        Vec3(object["point"][0],
                             object["point"][1],
                             object["point"][2]),
                        Vec3(object["normal"][0],
                             object["normal"][1],
                             object["normal"][2]),
                        material));
            }
        }
    }

    if (config.contains("render"))
    {
        json render = config["render"];
        (scene.getCamera()).samples_per_pixel = render["samples_per_pixel"].get<int>();

    }

    return scene;
}