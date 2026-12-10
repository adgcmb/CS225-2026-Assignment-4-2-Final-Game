#pragma once

#include "Bullet.hh"
#include "Player.hh"
#include <memory>

class BulletSpawner
{
public:
    static std::unique_ptr<Bullet> Shoot(const std::shared_ptr<Player>& player);
};