#include "Bullet.hh"
#include <AEEngine.h>
#include <imgui/imgui.h>
#include <cmath>
#include <cstdlib>

static const int POOL_SIZE = 10;
static const int CHUNK_SIZE = sizeof(Bullet);
static char buffer[POOL_SIZE * CHUNK_SIZE];
static bool occupied[POOL_SIZE];

Bullet::Bullet(float x, float y, float targetX, float targetY)
{
    this->x = x;
    this->y = y;

    speed = 600.0f;
    radius = 5.0f;

    dx = targetX - x;
    dy = targetY - y;

    float length = std::sqrt(dx * dx + dy * dy);

    if (length > 0.0f)
    {
        dx /= length;
        dy /= length;
    }

    position = new PositionComponent(static_cast<int>(x), static_cast<int>(y));

    attach(position);
}

void Bullet::Update()
{
    float dt = AEGetFrameTime();

    x += dx * speed * dt;
    y += dy * speed * dt;

    position->setPosition(static_cast<int>(x), static_cast<int>(y));
}

void Bullet::Draw()
{
    for (float r = radius; r > 0; r -= 0.5f)
    {
        AEGfxCircle(x, y, r, AE_COLORS_WHITE, 20);
    }
}

bool Bullet::IsOutside() const
{
    float halfWidth = AEGetSysWindowWidth() / 2.0f;
    float halfHeight = AEGetSysWindowHeight() / 2.0f;

    return (x > halfWidth || x < -halfWidth || y > halfHeight || y < -halfHeight);
}

float Bullet::getX() const
{
    return x;
}

float Bullet::getY() const
{
    return y;
}

float Bullet::getRadius() const
{
    return radius;
}

void* Bullet::operator new(std::size_t bytes)
{
    if (bytes != CHUNK_SIZE)
    {
        std::abort();
    }

    for (int i = 0; i < POOL_SIZE; ++i)
    {
        if (!occupied[i])
        {
            void* address = buffer + i * CHUNK_SIZE;

            occupied[i] = true;

            return address;
        }
    }

    std::abort();
}

void Bullet::operator delete(void* ptr)
{
    if (ptr == nullptr)
    {
        return;
    }

    char* address = static_cast<char*>(ptr);

    int index = (address - buffer) / CHUNK_SIZE;

    occupied[index] = false;
}
