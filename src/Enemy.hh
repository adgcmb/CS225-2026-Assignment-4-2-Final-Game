#pragma once

#include "Framework/entity.hh"
#include "Components/position_component.hh"
#include "Player.hh"

class Enemy : public Entity
{
private:
    PositionComponent* position;
    std::weak_ptr<Player> player;

    float x;
    float y;
    float speed;
    float radius;

    bool active = true;

public:
    Enemy(float x, float y, std::shared_ptr<Player> player);

    void Update() override;
    void Draw() override;

    float getX() const;
    float getY() const;
    float getRadius() const;

    bool isActive() const { return active; }

    void deactivate() { active = false; }

    void activate(float newX, float newY);

    void setSpeed(float newSpeed) { speed = newSpeed; }
};