#pragma once

class IShooter {
public:
    virtual ~IShooter() = default;
    virtual bool TryShoot() = 0;
};
