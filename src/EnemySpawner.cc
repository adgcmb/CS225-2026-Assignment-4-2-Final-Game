#include "EnemySpawner.hh"
#include "EnemyPool.hh"
#include <AEEngine.h>
#include <cstdlib>
#include <ctime>

void EnemySpawner::SpawnEnemy(std::vector<std::unique_ptr<Enemy>> &enemies)
{
    static bool initialized = false;

    if (!initialized)
    {
        srand(static_cast<unsigned int>(time(nullptr)));
        initialized = true;
    }

    int halfWidth = AEGetSysWindowWidth() / 2;
    int halfHeight = AEGetSysWindowHeight() / 2;

    int side = rand() % 4;

    float x = 0;
    float y = 0;

    switch (side)
    {
    case 0:
        x = -halfWidth;
        y = rand() % (halfHeight * 2) - halfHeight;
        break;

    case 1:
        x = halfWidth;
        y = rand() % (halfHeight * 2) - halfHeight;
        break;

    case 2:
        x = rand() % (halfWidth * 2) - halfWidth;
        y = halfHeight;
        break;

    case 3:
        x = rand() % (halfWidth * 2) - halfWidth;
        y = -halfHeight;
        break;
    }

    EnemyPool::Spawn(enemies, x, y);
}