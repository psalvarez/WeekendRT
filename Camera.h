#ifndef CAMERA_H
#define CAMERA_H

#include "RTWeekend.h"

#include "Color.h"
#include "Hittable.h"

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
                vec3 PixelCenter = m_Pixel00Location + (i * m_PixelDeltaU) + (j * m_PixelDeltaV);
                vec3 RayDirection = PixelCenter - m_CameraOrigin;
                Ray R(m_CameraOrigin, RayDirection);

                vec3 PixelColor = rayColor(R, World);
                writeColor(std::cout, PixelColor);
            }
        }
        std::clog << "\rDone.               \n";

    }

    float AspectRatio = 16.0 / 9.0;
    int ImageWidth = 400;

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

    Color rayColor(const Ray& R, const Hittable& World)
    {
        HitRecord Rec;
        if (World.hit(R, Interval(0, RTWeekend::k_Infinity), Rec))
            return 0.5 * (Rec.Normal + vec3(1, 1, 1));

        vec3 UnitDirection = UnitVector(R.Direction());
        float a = 0.5 * (UnitDirection.y() + 1.0);
        return (1.0 - a) * vec3(1.0, 1.0, 1.0) + a * vec3(0.5, 0.7, 1.0);
    }

    int m_ImageHeight;
    vec3 m_CameraOrigin;
    vec3 m_Pixel00Location;
    vec3 m_PixelDeltaU;
    vec3 m_PixelDeltaV;
};

#endif