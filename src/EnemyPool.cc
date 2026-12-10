#include "EnemyPool.hh"
#include <algorithm>

static const int POOL_SIZE = 20;

void EnemyPool::Init(std::vector<std::unique_ptr<Enemy>>& enemies, const std::shared_ptr<Player>& player)
{
    for (int i = 0; i < POOL_SIZE; i++)
    {
        enemies.push_back(std::make_unique<Enemy>(0, 0, player));

        enemies.back()->deactivate();
    }
}

void EnemyPool::Spawn(std::vector<std::unique_ptr<Enemy>>& enemies, float x, float y)
{
    auto it = std::find_if(enemies.begin(), enemies.end(),
        [](const auto& enemy)
        {
            return !enemy->isActive();
        }
    );

    if (it != enemies.end())
    {
        (*it)->activate(x, y);
    }
}