#ifndef VEC3_H
#define VEC3_H

#include <math.h>
#include <stdlib.h>
#include <iostream>

#include "RTWeekend.h"

class vec3
{
public:
    vec3() {};
    vec3(float E0, float E1, float E2)
    {
        E[0] = E0;
        E[1] = E1;
        E[2] = E2;
    };

    inline float x() { return E[0]; };
    inline float y() { return E[1]; };
    inline float z() { return E[2]; };

    inline const vec3& operator+() const { return *this; }
    inline vec3 operator-() const { return vec3(-E[0], -E[1], -E[2]); }
    inline float operator[](int i) const { return E[i]; }
    inline float& operator[](int i) { return E[i]; }

    inline vec3& operator+=(const vec3& V2);
    inline vec3& operator-=(const vec3& V2);
    inline vec3& operator*=(const vec3& V2);
    inline vec3& operator/=(const vec3& V2);
    inline vec3& operator*=(const float F);
    inline vec3& operator/=(const float F);

    inline float length() const
    {
        return sqrt(E[0] * E[0] + E[1] * E[1] + E[2] * E[2]);
    }

    inline float squaredLength() const
    {
        return E[0] * E[0] + E[1] * E[1] + E[2] * E[2];
    }

    // Return true if the vector is close to zero in all dimensions
    bool nearZero() const
    {
        float S = 1e-8;
        return (fabs(E[0]) < S) && (fabs(E[1]) < S) && (fabs(E[2]) < S);
    }

    static vec3 random()
    {
        return vec3(RTWeekend::randomDouble(), RTWeekend::randomDouble(), RTWeekend::randomDouble());
    }

    static vec3 random(double Min, double Max)
    {
        return vec3(RTWeekend::randomDouble(Min, Max), RTWeekend::randomDouble(Min, Max), RTWeekend::randomDouble(Min, Max));
    }

    inline void makeUnitVector();

    float E[3];
};

inline std::istream& operator>>(std::istream& is, vec3& In)
{
    is >> In.E[0] >> In.E[1] >> In.E[2];
}

inline std::ostream& operator<<(std::ostream& os, vec3& Out)
{
    os << Out.E[0] << Out.E[1] << Out.E[2];
}

inline void vec3::makeUnitVector()
{
    float K = 1.0 / length();
    E[0] *= K;
    E[1] *= K;
    E[2] *= K;
}

inline vec3 operator+(const vec3& V1, const vec3& V2)
{
    return vec3(V1.E[0] + V2.E[0], V1.E[1] + V2.E[1], V1.E[2] + V2.E[2]);
}

inline vec3 operator-(const vec3& V1, const vec3& V2)
{
    return vec3(V1.E[0] - V2.E[0], V1.E[1] - V2.E[1], V1.E[2] - V2.E[2]);
}

inline vec3 operator*(const vec3& V1, const vec3& V2)
{
    return vec3(V1.E[0] * V2.E[0], V1.E[1] * V2.E[1], V1.E[2] * V2.E[2]);
}

inline vec3 operator/(const vec3& V1, const vec3& V2)
{
    return vec3(V1.E[0] / V2.E[0], V1.E[1] / V2.E[1], V1.E[2] / V2.E[2]);
}

inline vec3 operator*(float F, const vec3& V)
{
    return vec3(F * V.E[0], F * V.E[1], F * V.E[2]);
}

inline vec3 operator/(const vec3& V, float F)
{
    return vec3(V.E[0] / F, V.E[1] / F, V.E[2] / F);
}

inline float dot(const vec3& V1, const vec3& V2)
{
    return V1.E[0] * V2.E[0] + V1.E[1] * V2.E[1] + V1.E[2] * V2.E[2];
}

inline vec3 cross(const vec3& V1, const vec3& V2)
{
    return vec3(
        (V1.E[1] * V2.E[2] - V1.E[2] * V2.E[1]),
        (V1.E[2] * V2.E[0] - V1.E[0] * V2.E[2]),
        (V1.E[0] * V2.E[1] - V1.E[1] * V2.E[0])
    );
}

inline vec3& vec3::operator+=(const vec3& V)
{
    E[0] += V.E[0];
    E[1] += V.E[1];
    E[2] += V.E[2];
    return *this;
}

inline vec3& vec3::operator*=(const vec3& V)
{
    E[0] *= V.E[0];
    E[1] *= V.E[1];
    E[2] *= V.E[2];
    return *this;
}

inline vec3& vec3::operator/=(const vec3& V)
{
    E[0] /= V.E[0];
    E[1] /= V.E[1];
    E[2] /= V.E[2];
    return *this;
}

inline vec3& vec3::operator-=(const vec3& V)
{
    E[0] -= V.E[0];
    E[1] -= V.E[1];
    E[2] -= V.E[2];
    return *this;
}

inline vec3& vec3::operator*=(const float K)
{
    E[0] *= K;
    E[1] *= K;
    E[2] *= K;
    return *this;
}

inline vec3& vec3::operator/=(const float K)
{
    float F = 1.0 / K;
    E[0] *= F;
    E[1] *= F;
    E[2] *= F;
    return *this;
}

inline vec3 UnitVector(vec3 V)
{
    return V / V.length();
}

// Rejection method: generate random vectors in the unit cube until 
inline vec3 randomInUnitSphere()
{
    while (true)
    {
        vec3 P = vec3::random(-1, 1);
        if (P.squaredLength() < 1)
            return P;
    }
}

inline vec3 randomInUnitDisk()
{
    while (true)
    {
        vec3 P = vec3(RTWeekend::randomDouble(-1, 1), RTWeekend::randomDouble(-1, 1), 0);
        if (P.squaredLength() < 1)
            return P;
    }
}

inline vec3 randomUnitVector()
{
    return UnitVector(randomInUnitSphere());
}

inline vec3 randomOnHemisphere(const vec3& Normal)
{
    vec3 OnUnitSphere = randomUnitVector();
    if (dot(OnUnitSphere, Normal) > 0.0)
        return OnUnitSphere;
    else
        return -OnUnitSphere;
}

inline vec3 reflect(const vec3& Incident, const vec3& Normal)
{
    return Incident - 2 * dot(Incident, Normal) * Normal;
}

inline vec3 refract(const vec3& Incident, const vec3& Normal, double EtaIOverEtaR)
{
    double CosTheta = fmin(dot(-Incident, Normal), 1.);
    vec3 ROutPerp = EtaIOverEtaR * (Incident + CosTheta * Normal);
    vec3 ROutParallel = -sqrt(fabs(1. - ROutPerp.squaredLength())) * Normal;

    return ROutParallel + ROutPerp;
}

#endif
