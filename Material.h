#ifndef MATERIAL_H
#define MATERIAL_H

#include "RTWeekend.h"

class HitRecord;

class Material
{
public:
    virtual ~Material() = default;

    virtual bool scatter(const Ray& RIn, const HitRecord& Rec, Color& Attenuation, Ray& Scattered) const = 0;
};

class Lambertian : public Material
{
public:
    Lambertian(const Color& _Albedo) : m_Albedo(_Albedo) {}

    bool scatter(const Ray& RIn, const HitRecord& Rec, Color& Attenuation, Ray& Scattered) const override
    {
        vec3 ScatterDirection = Rec.Normal + randomUnitVector();

        // Catch zero scatter direction
        if (ScatterDirection.nearZero())
            ScatterDirection = Rec.Normal;

        Scattered = Ray(Rec.Point, ScatterDirection);
        Attenuation = m_Albedo;
        return true;
    }

private:
    Color m_Albedo;
};

class Metal : public Material
{
public:
    Metal(const Color& Albedo, double Fuzz)  : m_Albedo(Albedo), m_Fuzz(Fuzz < 1 ? Fuzz : 1) {}

    bool scatter(const Ray& RIn, const HitRecord& Rec, Color& Attenuation, Ray& Scattered) const override
    {
        vec3 Reflected = reflect(UnitVector(RIn.Direction()), Rec.Normal);
        Scattered = Ray(Rec.Point, Reflected + m_Fuzz * randomUnitVector());
        Attenuation = m_Albedo;

        return true;
    }

private:
    Color m_Albedo;
    double m_Fuzz;
};

class Dielectric : public Material
{
public:
    Dielectric(double RefractionIdx) : m_RefractionIdx(RefractionIdx) {}

    bool scatter(const Ray& RIn, const HitRecord& Rec, Color& Attenuation, Ray& Scattered) const override
    {
        Attenuation = Color(1.0, 1.0, 1.0);
        double RefractionRatio = Rec.FrontFace ? (1. / m_RefractionIdx) : m_RefractionIdx;

        vec3 UnitDirection = UnitVector(RIn.Direction());
        double CosTheta = fmin(dot(-UnitDirection, Rec.Normal), 1.);
        double SinTheta = sqrt(1.0 - CosTheta * CosTheta);

        bool CannotRefract = RefractionRatio * SinTheta > 1.0;
        vec3 NewDir;

        if (CannotRefract || (reflectance(CosTheta, RefractionRatio) > RTWeekend::randomDouble()))
            NewDir = reflect(UnitDirection, Rec.Normal);
        else
            NewDir = refract(UnitDirection, Rec.Normal, RefractionRatio);

        Scattered = Ray(Rec.Point, NewDir);
        return true;
    }

private:
    double m_RefractionIdx;

    static double reflectance(double Cos, double RefractionRatio)
    {
        // Schlick#s arpproximation for reflectance
        double R0 = (1 - RefractionRatio) / (1 + RefractionRatio);
        R0 = R0 * R0;

        return  R0 + (1 - R0) * pow((1 - Cos), 5);
    }
};

#endif // !MATERIAL_H
