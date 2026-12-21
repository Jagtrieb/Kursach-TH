#pragma once

class IHittable {
public:
    virtual ~IHittable() = default;
    virtual void BeingHit(int Value) = 0;
};
