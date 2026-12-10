#pragma once

#include <vector>
#include <memory>
#include "Enemy.hh"
#include "Player.hh"

class EnemyPool
{
public:
    static void Init(std::vector<std::unique_ptr<Enemy>>& enemies, const std::shared_ptr<Player>& player);

    static void Spawn(std::vector<std::unique_ptr<Enemy>>& enemies, float x, float y);
};