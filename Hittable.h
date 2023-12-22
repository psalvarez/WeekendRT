#ifndef HITTABLE_H
#define HITTABLE_H

#include "Ray.h"

class HitRecord
{
public:
    vec3 Point;
    vec3 Normal;
    double t;
    // Whether the "outwardNormal" was facing for or against the ray
    bool FrontFace;

    // Sets the hit record normal vector
    void setFaceNormal(const Ray& R, const vec3& OutwardNormal)
    {
        // NOTE: Parameter `outwardNormal` is assumed to have unit length
        FrontFace = dot(R.Direction(), OutwardNormal) < 0;
        // Force the stored normal to always face against the ray
        Normal = FrontFace ? OutwardNormal : -OutwardNormal;
    }
};

class Hittable
{
public:
    virtual ~Hittable() = default;

    virtual bool hit(const Ray& R, double TMin, double TMax, HitRecord& Rec) const = 0;
};

#endif
