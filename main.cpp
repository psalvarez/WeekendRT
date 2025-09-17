#include "RTWeekend.h"

#include "Camera.h"
#include "Color.h"
#include "HittableList.h"
#include "Material.h"
#include "Sphere.h"

#include <iostream>

// Run it in bash with: ./Debug/WeekendRT.exe > render.ppm

void originalScene()
{
    HittableList World;

    // Materials
    std::shared_ptr<Lambertian> GroundMat = std::make_shared<Lambertian>(Color(0.8, 0.8, 0.0));
    std::shared_ptr<Lambertian> CenterMat = std::make_shared<Lambertian>(Color(0.1, 0.2, 0.5));
    std::shared_ptr<Dielectric> LeftMat   = std::make_shared<Dielectric>(1.5);
    std::shared_ptr<Metal>      RightMat  = std::make_shared<Metal>(Color(0.8, 0.6, 0.2), 0.3);

    // Assets
    World.add(std::make_shared<Sphere>(vec3( 0.0, -100.5, -1.0), 100.0, GroundMat));
    World.add(std::make_shared<Sphere>(vec3( 0.0,    0.0, -1.0),   0.5, CenterMat));
    // The next two make a single hollow glass sphere. Uncomment the third to fill it with a matte
    World.add(std::make_shared<Sphere>(vec3(-1.0,    0.0, -1.0),   0.5, LeftMat));
    World.add(std::make_shared<Sphere>(vec3(-1.0,    0.0, -1.0),  -0.4, LeftMat));
    //World.add(std::make_shared<Sphere>(vec3(-1.0,    0.0, -1.0),  0.38, CenterMat));
    World.add(std::make_shared<Sphere>(vec3( 1.0,    0.0, -1.0),   0.5, RightMat));

    Camera Cam;
    Cam.AspectRatio = 16.0 / 9.0;
    Cam.ImageWidth = 400;
    Cam.SamplesPerPixel = 100;
    Cam.MaxDepth = 50;

    Cam.VFov = 20;
    Cam.LookFrom = vec3(-2, 2, 1);
    Cam.LookAt = vec3(0, 0, -1);
    Cam.VUp = vec3(0, 1, 0);

    Cam.DefocusAngle = 10.0;
    Cam.FocusDist = 3.4;

    Cam.render(World);

}

void bigScene()
{
    HittableList World;

    // Ground sphere
    std::shared_ptr<Lambertian> GroundMat = std::make_shared<Lambertian>(Color(0.5, 0.5, 0.5));
    World.add(std::make_shared<Sphere>(vec3(0.0, -1000, 0), 1000.0, GroundMat));

    // Assets
    for (int a = -11; a < 11; a++)
    {
        for (int b = -11; b < 11; b++)
        {
            double ChooseMat = RTWeekend::randomDouble();
            vec3 Center(a + 0.9 * RTWeekend::randomDouble(), 0.2, b + 0.9 * RTWeekend::randomDouble());

            if ((Center - vec3(4, 0.2, 0.)).length() > 0.9)
            {
                std::shared_ptr<Material> SphereMaterial;

                if (ChooseMat < 0.8)
                {
                    // Diffuse
                    vec3 Albedo = Color::random() * Color::random();
                    SphereMaterial = std::make_shared<Lambertian>(Albedo);
                    World.add(std::make_shared<Sphere>(Center, 0.2, SphereMaterial));
                }
                else if (ChooseMat < 0.95)
                {
                    // Metal
                    vec3 Albedo = Color::random(0.5, 1.);
                    double Fuzz = RTWeekend::randomDouble(0, 0.5);
                    SphereMaterial = std::make_shared<Metal>(Albedo, Fuzz);
                    World.add(std::make_shared<Sphere>(Center, 0.2, SphereMaterial));
                }
                else
                {
                    // Glass
                    SphereMaterial = std::make_shared<Dielectric>(0.5);
                    World.add(std::make_shared<Sphere>(Center, 0.2, SphereMaterial));
                }
            }
        }
    }

    std::shared_ptr<Material> Material1 = std::make_shared<Dielectric>(1.5);
    World.add(std::make_shared<Sphere>(vec3(0, 1, 0), 1.0, Material1));

    std::shared_ptr<Material> Material2 = std::make_shared<Lambertian>(Color(0.4, 0.2, 0.1));
    World.add(std::make_shared<Sphere>(vec3(-4, 1, 0), 1.0, Material2));

    std::shared_ptr<Material> Material3 = std::make_shared<Metal>(Color(0.7, 0.6, 0.5), 0.0);
    World.add(std::make_shared<Sphere>(vec3(4, 1, 0), 1.0, Material3));

    // Camera
    Camera Cam;
    Cam.AspectRatio = 16.0 / 9.0;
    Cam.ImageWidth = 1200;
    Cam.SamplesPerPixel = 500;
    Cam.MaxDepth = 50;

    Cam.VFov = 20;
    Cam.LookFrom = vec3(13, 2, 3);
    Cam.LookAt = vec3(0, 0, 0);
    Cam.VUp = vec3(0, 1, 0);

    Cam.DefocusAngle = 0.6;
    Cam.FocusDist = 10.0;

    Cam.render(World);

}

int main()
{
    //originalScene();
    bigScene();
}