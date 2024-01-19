#ifndef RTWEEKEND_H
#define RTWEEKEND_H

#include <cmath>
#include <limits>
#include <memory>
#include <cstdlib>

namespace RTWeekend
{

    // Constants
    const double k_Infinity = std::numeric_limits<double>::infinity();
    const double k_Pi = 3.1415926535897932385;

    // Utility functions
    inline double degreesToRadians(double Degrees)
    {
        return Degrees * k_Pi / 180.0;
    }

    // Returns a random real in [0,1)
    inline double randomDouble()
    {
        return rand() / (RAND_MAX + 1.0);
    }

    // Returns a random real in [min,max)
    inline double randomDouble(double min, double max)
    {
        return min + (max - min) * randomDouble();
    }
}

// Common Headers
#include "Ray.h"
#include "vec3.h"
#include "Interval.h"

#endif