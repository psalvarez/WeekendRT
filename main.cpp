#include "RTWeekend.h"

#include "Camera.h"
#include "Sphere.h"
#include "HittableList.h"

#include <iostream>

// Run it in bash with: ./Debug/WeekendRT.exe > render.ppm

int main()
{
    HittableList World;
    World.add(std::make_shared<Sphere>(vec3(0, 0, -1), 0.5));
    World.add(std::make_shared<Sphere>(vec3(0, -100.5, -1), 100));

    Camera Cam;
    Cam.AspectRatio = 16.0 / 9.0;
    Cam.ImageWidth = 400;
    Cam.SamplesPerPixel = 100;
    Cam.MaxDepth = 50;

    Cam.render(World);
}