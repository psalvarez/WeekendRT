#include "RTWeekend.h"

#include "Camera.h"
#include "Color.h"
#include "HittableList.h"
#include "Material.h"
#include "Sphere.h"

#include <iostream>

// Run it in bash with: ./Debug/WeekendRT.exe > render.ppm

int main()
{
    HittableList World;

    // Materials
    std::shared_ptr<Lambertian> GroundMat = std::make_shared<Lambertian>(Color(0.8, 0.8, 0.0));
    std::shared_ptr<Lambertian> CenterMat = std::make_shared<Lambertian>(Color(0.7, 0.3, 0.3));
    std::shared_ptr<Metal>      LeftMat   = std::make_shared<Metal>(Color(0.8, 0.8, 0.8));
    std::shared_ptr<Metal>      RightMat  = std::make_shared<Metal>(Color(0.8, 0.6, 0.2));

    // Assets
    World.add(std::make_shared<Sphere>(vec3( 0.0, -100.5, -1.0), 100.0, GroundMat));
    World.add(std::make_shared<Sphere>(vec3( 0.0,    0.0, -1.0),   0.5, CenterMat));
    World.add(std::make_shared<Sphere>(vec3(-1.0,    0.0, -1.0),   0.5, LeftMat));
    World.add(std::make_shared<Sphere>(vec3( 1.0,    0.0, -1.0),   0.5, RightMat));

    Camera Cam;
    Cam.AspectRatio = 16.0 / 9.0;
    Cam.ImageWidth = 400;
    Cam.SamplesPerPixel = 100;
    Cam.MaxDepth = 50;

    Cam.render(World);
}