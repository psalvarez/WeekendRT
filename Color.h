#ifndef COLOR_H
#define COLOR_H

#include "vec3.h"

#include <iostream>

using Color = vec3;

void writeColor(std::ostream& out, Color PixelColor)
{
    std::cout << static_cast<int>(255.999 * PixelColor.x()) << " "   // R
              << static_cast<int>(255.999 * PixelColor.y()) << " "   // G
              << static_cast<int>(255.999 * PixelColor.z()) << "\n"; // B
}

#endif