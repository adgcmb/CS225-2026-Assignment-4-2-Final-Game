#pragma once

#include <vector>
#include <memory>
#include "Enemy.hh"

class EnemySpawner
{
public:
    static void SpawnEnemy(std::vector<std::unique_ptr<Enemy>>& enemies);
};