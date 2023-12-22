#include "RTWeekend.h"

#include "Hittable.h"
#include "HittableList.h"
#include "Sphere.h"

#include <iostream>

// TODO: should add the Color class, like in the book. At the moment it's just
// an alias for vec3, but I get a feeling that it's going to bite me in the ass
// at one point by extending it.
vec3 rayColor(const Ray& R, const Hittable& World)
{
    HitRecord Rec;
    if (World.hit(R, 0, RTWeekend::k_Infinity, Rec))
        return 0.5 * (Rec.Normal + vec3(1, 1, 1));

    vec3 UnitDirection = UnitVector(R.Direction());
    float a = 0.5 * (UnitDirection.y() + 1.0);
    return (1.0 - a)* vec3(1.0, 1.0, 1.0) + a * vec3(0.5, 0.7, 1.0);
}

// Run it in bash with: ./Debug/WeekendRT.exe > render.ppm

int main()
{
    // {{ Image and Camera settings
    float AspectRatio = 16.0 / 9.0;
    int ImageWidth = 400;

    // Calculate height and ensure it's at least 1
    int ImageHeight = static_cast<int>(ImageWidth / AspectRatio);
    ImageHeight = ImageHeight < 1 ? 1 : ImageHeight;

    float ViewportHeight = 2.0;
    float ViewportWidth = ViewportHeight * (static_cast<float>(ImageWidth) / ImageHeight);

    float FocalLength = 1.0;
    // The point in 3D where the eye (camera center) is
    vec3 CameraOrigin(0.0, 0.0, 0.0);

    // The vectors that represent the viewport dimensions (Left to Right, Top to Bottom)
    vec3 ViewportU = vec3(ViewportWidth, 0, 0);
    vec3 ViewportV = vec3(0, -ViewportHeight, 0);

    vec3 PixelDeltaU = ViewportU / ImageWidth;
    vec3 PixelDeltaV = ViewportV / ImageHeight;

    // Location of upper left pixel
    vec3 ViewportUpperLeft = CameraOrigin - vec3(0, 0, FocalLength) - ViewportU / 2 - ViewportV / 2;
    vec3 Pixel00Location = ViewportUpperLeft + 0.5 * (PixelDeltaU + PixelDeltaV);

    // }} Image and Camera Settings

    // {{ Generate World
    HittableList World;
    World.add(std::make_shared<Sphere>(vec3(0, 0, -1), 0.5));
    World.add(std::make_shared<Sphere>(vec3(0, -100.5, -1), 100));

    // }} Generate World

    std::cout << "P3\n" << ImageWidth << " " << ImageHeight << "\n255\n";
    for (int j = 0; j < ImageHeight; j++)
    {
        for (int i = 0; i < ImageWidth; ++i)
        {
            vec3 PixelCenter = Pixel00Location + (i * PixelDeltaU) + (j * PixelDeltaV);
            vec3 RayDirection = PixelCenter - CameraOrigin;
            Ray R(CameraOrigin, RayDirection);
            vec3 Col = rayColor(R, World);
            //vec3 Col = vec3(PixelCoord.x(), PixelCoord.y(), 0.2);
            int ir = static_cast<int>(255.999 * Col.r());
            int ig = static_cast<int>(255.999 * Col.g());
            int ib = static_cast<int>(255.999 * Col.b());

            std::cout << ir << " " << ig << " " << ib << "\n";
        }
    }
}