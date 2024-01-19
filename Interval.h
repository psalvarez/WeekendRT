#ifndef INTERVAL_H
#define INTERVAL_H

class Interval
{
public:
    double Min, Max;

    Interval() : Min(+RTWeekend::k_Infinity), Max(-RTWeekend::k_Infinity) {} // Empty default interval
    Interval(double _Min, double _Max) : Min(_Min), Max(_Max) {}

    bool contains(double X) const
    {
        return (Min <= X) && (X <= Max);
    }

    bool surrounds(double X) const
    {
        return (Min < X) && (X < Max);
    }

    double clamp(double x) const
    {
        if (x < Min) return Min;
        if (x > Max) return Max;
        return x;
    }

    static const Interval k_Empty, k_Universe;
};

const static Interval k_Empty(+RTWeekend::k_Infinity, -RTWeekend::k_Infinity);
const static Interval k_Universe(-RTWeekend::k_Infinity, +RTWeekend::k_Infinity);

#endif