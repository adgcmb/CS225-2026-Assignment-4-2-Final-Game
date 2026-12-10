#include "Player.hh"
#include <AEEngine.h>
#include <imgui/imgui.h>
#include <cmath>

Player::Player(float x, float y)
{
    this->x = x;
    this->y = y;

    speed = 250.0f;
    radius = 20.0f;

    position = new PositionComponent(static_cast<int>(x), static_cast<int>(y));

    attach(position);
}

void Player::Update()
{
    float dt = AEGetFrameTime();

    float dx = 0.0f;
    float dy = 0.0f;

    if (AEInputKeyPressed('W'))
    {
        dy += 1.0f;
    }

    if (AEInputKeyPressed('S'))
    {
        dy -= 1.0f;
    }

    if (AEInputKeyPressed('A'))
    {
        dx -= 1.0f;
    }

    if (AEInputKeyPressed('D'))
    {
        dx += 1.0f;
    }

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

void Player::Draw()
{
    for (float r = radius; r > 0; r -= 0.5f)
    {
        AEGfxCircle(x, y, r, AE_COLORS_ORANGE, 40);
    }
}

float Player::getX() const
{
    return x;
}

float Player::getY() const
{
    return y;
}

float Player::getRadius() const
{
    return radius;
}