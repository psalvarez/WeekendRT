#ifndef SPHERE_H
#define SPHERE_H

#include "Hittable.h"
#include "vec3.h"

class Sphere : public Hittable
{
public:
    Sphere(vec3 _Center, double _Radius, std::shared_ptr<Material> _Material) : m_Center(_Center), m_Radius(_Radius), m_Material(_Material) {}

    bool hit(const Ray& R, Interval RayT, HitRecord& Rec) const override
    {
        // This is a quadratic equation
        vec3 OriginToCenter = R.Origin() - m_Center;
        // This is the solution of a quadratic equation simplified to this particular case
        float a = R.Direction().squaredLength();
        float half_b = dot(R.Direction(), OriginToCenter);
        float c = dot(OriginToCenter, OriginToCenter) - m_Radius * m_Radius;
        // The member inside the square root b^2 - 4*a*c
        float Discriminant = (half_b * half_b - a * c);
        if (Discriminant < 0)
            return false;

        float SqrtDiscriminant = sqrt(Discriminant);

        // Find the nearest root that lies in the acceptable range
        float Root = (-half_b - SqrtDiscriminant) / a;
        if (!RayT.surrounds(Root))
        {
            Root = (-half_b + SqrtDiscriminant) / a;
            if (!RayT.surrounds(Root))
                return false;
        }

        Rec.t = Root;
        Rec.Point = R.At(Rec.t);
        vec3 OutwardNormal = (Rec.Point - m_Center) / m_Radius;
        Rec.setFaceNormal(R, OutwardNormal);
        Rec.Mat = m_Material;

        // This is the closest hit
        return  true;
    }

private:
    vec3 m_Center;
    double m_Radius;
    std::shared_ptr<Material> m_Material;
};

#endif
