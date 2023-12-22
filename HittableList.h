#ifndef HITTABLE_LIST_H
#define HITTABLE_LIST_H

#include "Hittable.h"

#include <memory>
#include <vector>

class HittableList : public Hittable
{
public:
    std::vector<std::shared_ptr<Hittable>> Objects;

    HittableList() {}
    HittableList(std::shared_ptr<Hittable> object) { add(object); }

    void clear() { Objects.clear(); }
    
    void add(std::shared_ptr<Hittable> Object)
    {
        Objects.push_back(Object);
    }

    bool hit(const Ray& R, double TMin, double TMax, HitRecord& Rec) const override
    {
        HitRecord TempRec;
        bool HitAnything = false;
        double ClosestSoFar = TMax;

        for (const auto& Object : Objects)
        {
            if (Object->hit(R, TMin, ClosestSoFar, TempRec))
            {
                HitAnything = true;
                ClosestSoFar = TempRec.t;
                Rec = TempRec;
            }
        }

        return HitAnything;
    }
};

#endif