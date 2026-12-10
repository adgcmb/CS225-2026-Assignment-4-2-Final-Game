#include "Enemy.hh"
#include <AEEngine.h>
#include <imgui/imgui.h>
#include <cmath>

Enemy::Enemy(float x, float y, std::shared_ptr<Player> player)
{
    this->x = x;
    this->y = y;
    this->player = player;

    speed = 80.0f;
    radius = 15.0f;

    position = new PositionComponent(static_cast<int>(x), static_cast<int>(y));

    attach(position);
}

void Enemy::Update()
{
    if (!active)
    {
        return;
    }

    auto target = player.lock();

    if (!target)
    {
        return;
    }

    float dt = AEGetFrameTime();

    float dx = target->getX() - x;
    float dy = target->getY() - y;

    float length = std::sqrt(dx * dx + dy * dy);

    if (length > 0.0f)
    {
        dx /= length;
        dy /= length;
    }

    x += dx * speed * dt;
    y += dy * speed * dt;

    position->setPosition(static_cast<int>(x), static_cast<int>(y));
}

void Enemy::Draw()
{
    if (!active)
    {
        return;
    }

    for (float r = radius; r > 0; r -= 0.5f)
    {
        AEGfxCircle(x, y, r, AE_COLORS_RED, 40);
    };
}

float Enemy::getX() const
{
    return x;
}

float Enemy::getY() const
{
    return y;
}

float Enemy::getRadius() const
{
    return radius;
}

void Enemy::activate(float newX, float newY)
{
    x = newX;
    y = newY;

    position->setPosition(static_cast<int>(x), static_cast<int>(y));

    active = true;
}