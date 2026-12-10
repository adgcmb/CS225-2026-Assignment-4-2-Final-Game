#pragma once

#include <cstddef>
#include "Framework/entity.hh"
#include "Components/position_component.hh"

class Bullet : public Entity
{
private:
    PositionComponent* position;

    float x;
    float y;

    float dx;
    float dy;

    float speed;
    float radius;

    bool active = true;

public:
    Bullet(float x, float y, float targetX, float targetY);

    void Update() override;
    void Draw() override;

    bool IsOutside() const;

    float getX() const;
    float getY() const;
    float getRadius() const;

    bool isActive() const { return active; }

    void deactivate() { active = false; }

    static void* operator new(std::size_t size);
    static void operator delete(void* ptr) noexcept;
};