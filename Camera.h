#ifndef CAMERA_H
#define CAMERA_H

#include "RTWeekend.h"

#include "Color.h"
#include "Hittable.h"
#include "Material.h"

#include <iostream>

class Camera
{
public:
    void render(const Hittable& World)
    {
        initialize();
        std::cout << "P3\n" << ImageWidth << " " << m_ImageHeight << "\n255\n";
        for (int j = 0; j < m_ImageHeight; j++)
        {
            std::clog << "\rScanlines remaining " << (m_ImageHeight - j) << " " << std::flush;
            for (int i = 0; i < ImageWidth; ++i)
            {
                Color PixelColor(0, 0, 0);
                for (int Sample = 0; Sample < SamplesPerPixel; ++Sample)
                {
                    Ray R = getRay(i, j);
                    PixelColor += rayColor(R, MaxDepth, World);
                }

                writeColor(std::cout, PixelColor, SamplesPerPixel);
            }
        }
        std::clog << "\rDone.               \n";

    }

    float AspectRatio = 16.0 / 9.0;
    int ImageWidth = 400;
    int SamplesPerPixel = 10;
    int MaxDepth = 10; // Max number of ray bounces into scene

private:
    void initialize()
    {
        // Calculate height and ensure it's at least 1
        m_ImageHeight = static_cast<int>(ImageWidth / AspectRatio);
        m_ImageHeight = m_ImageHeight < 1 ? 1 : m_ImageHeight;

        float ViewportHeight = 2.0;
        float ViewportWidth = ViewportHeight * (static_cast<float>(ImageWidth) / m_ImageHeight);

        float FocalLength = 1.0;

        // The vectors that represent the viewport dimensions (Left to Right, Top to Bottom)
        vec3 ViewportU = vec3(ViewportWidth, 0, 0);
        vec3 ViewportV = vec3(0, -ViewportHeight, 0);

        m_PixelDeltaU = ViewportU / ImageWidth;
        m_PixelDeltaV = ViewportV / m_ImageHeight;

        // The point in 3D where the eye (camera center) is
        m_CameraOrigin = vec3(0.0, 0.0, 0.0);

        // Location of upper left pixel
        vec3 ViewportUpperLeft = m_CameraOrigin - vec3(0, 0, FocalLength) - ViewportU / 2 - ViewportV / 2;
        m_Pixel00Location = ViewportUpperLeft + 0.5 * (m_PixelDeltaU + m_PixelDeltaV);
    }

    // Get a randomly sampled camera ray for the pixel at location i,j.
    Ray getRay(int i, int j) const
    {
        vec3 PixelCenter = m_Pixel00Location + (i * m_PixelDeltaU) + (j * m_PixelDeltaV);
        vec3 PixelSample = PixelCenter + PixelSampleSquare();

        vec3 RayOrigin = m_CameraOrigin;
        vec3 RayDirection = PixelSample - RayOrigin;

        return Ray(RayOrigin, RayDirection);
    }

    // Note: a pixel is not a little square, but a point
    // Returns a random point in the square surrounding a pixel at the origin
    vec3 PixelSampleSquare() const
    {
        double Px = -0.5 + RTWeekend::randomDouble();
        double Py = -0.5 + RTWeekend::randomDouble();

        return (Px * m_PixelDeltaU) + (Py * m_PixelDeltaV);
    }

    Color rayColor(const Ray& R, int Depth, const Hittable& World)
    {
        HitRecord Rec;
        if (Depth <= 0)
            return Color(0, 0, 0);

        if (World.hit(R, Interval(0.001, RTWeekend::k_Infinity), Rec))
        {
            Ray Scattered;
            Color Attenuation;
            if (Rec.Mat->scatter(R, Rec, Attenuation, Scattered))
                return Attenuation * rayColor(Scattered, Depth - 1, World);

            return Color(0, 0, 0);
        }

        vec3 UnitDirection = UnitVector(R.Direction());
        float a = 0.5 * (UnitDirection.y() + 1.0);
        return (1.0 - a) * Color(1.0, 1.0, 1.0) + a * Color(0.5, 0.7, 1.0);
    }

    int m_ImageHeight;
    vec3 m_CameraOrigin;
    vec3 m_Pixel00Location;
    vec3 m_PixelDeltaU;
    vec3 m_PixelDeltaV;
};

#endif