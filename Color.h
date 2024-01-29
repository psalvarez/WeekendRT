#ifndef COLOR_H
#define COLOR_H

#include "vec3.h"

#include <iostream>

using Color = vec3;

inline double linearToGamma(double LinearComponent)
{
    return sqrt(LinearComponent);
}

void writeColor(std::ostream& out, Color PixelColor, int NSamples)
{
    float R = PixelColor.x();
    float G = PixelColor.y();
    float B = PixelColor.z();

    // Divide each color by the number of samples
    float Scale = 1.0 / NSamples;
    R *= Scale;
    G *= Scale;
    B *= Scale;

    // Apply gamma correction
    R = linearToGamma(R);
    G = linearToGamma(G);
    B = linearToGamma(B);

    static const Interval Intensity(0.000, 0.999);
    out << static_cast<int>(256 * Intensity.clamp(R)) << " "   // R
              << static_cast<int>(256 * Intensity.clamp(G)) << " "   // G
              << static_cast<int>(256 * Intensity.clamp(B)) << "\n"; // B
}

#endif