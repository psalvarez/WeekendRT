#ifndef RTWEEKEND_H
#define RTWEEKEND_H

#include <cmath>
#include <limits>
#include <memory>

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

}

// Common Headers
#include "Ray.h"
#include "vec3.h"
#include "Interval.h"

#endif