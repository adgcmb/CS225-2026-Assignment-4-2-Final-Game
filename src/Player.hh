#pragma once

#include "Framework/entity.hh"
#include "Components/position_component.hh"

class Player : public Entity
{
private:
    PositionComponent* position;

    float x;
    float y;
    float speed;
    float radius;

public:
    Player(float x, float y);

    void Update() override;
    void Draw() override;

    float getX() const;
    float getY() const;
    float getRadius() const;
};