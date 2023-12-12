#pragma once
#ifndef RAY
#define RAY
#include "vec3.h"

class Ray
{
public:
    Ray() {};
    Ray(const vec3& Origin, const vec3& Direction)
    {
        m_Origin = Origin;
        m_Direction = Direction;
    };

    vec3 Origin() const { return m_Origin; };
    vec3 Direction() const { return m_Direction; };
    vec3 At(float t) const { return m_Origin + t * m_Direction;  };

private:
    vec3 m_Origin;
    vec3 m_Direction;
};

#endif
