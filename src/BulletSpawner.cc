#include "BulletSpawner.hh"
#include <AEEngine.h>

std::unique_ptr<Bullet> BulletSpawner::Shoot(const std::shared_ptr<Player>& player)
{
    auto mouse = AEGetMouseData().position;

    return (std::make_unique<Bullet>(player->getX(), player->getY(), mouse.x, mouse.y));
}