#include "CollisionEventManager.hh"
#include "Enemy.hh"
#include "Bullet.hh"
#include "Player.hh"
#include <AEEngine.h>
#include <algorithm>

void CollisionEventManager::update()
{
    // Bullet - Enemy collisions
    std::for_each(bullets->begin(), bullets->end(),
        [&](const auto& bullet)
        {
            if (!bullet->isActive())
            {
                return;
            }

            auto it = std::find_if(enemies->begin(), enemies->end(),
                [&](const auto& enemy)
                {
                    if (!enemy->isActive())
                    {
                        return false;
                    }

                    AEVec2 bulletPosition = { bullet->getX(), bullet->getY() };

                    AEVec2 enemyPosition = { enemy->getX(), enemy->getY() };

                    return AEStaticCircleToStaticCircle(&bulletPosition, bullet->getRadius(), &enemyPosition, enemy->getRadius());
                }
            );

            if (it != enemies->end())
            {
                Bullet* hitBullet = bullet.get();
                Enemy* hitEnemy = it->get();

                eventManager->addEvent(
                    [hitBullet, hitEnemy]()
                    {
                        if (hitBullet->isActive() && hitEnemy->isActive())
                        {
                            hitBullet->deactivate();
                            hitEnemy->deactivate();
                        }
                    }
                );
            }
        }
    );

    // Player - Enemy collisions
    std::for_each(enemies->begin(), enemies->end(),
        [&](const auto& enemy)
        {
            if (!enemy->isActive())
            {
                return;
            }

            AEVec2 playerPosition = { player->getX(), player->getY() };

            AEVec2 enemyPosition = { enemy->getX(), enemy->getY() };

            if (AEStaticCircleToStaticCircle(&playerPosition, player->getRadius(), &enemyPosition, enemy->getRadius()))
            {
                Enemy* hitEnemy = enemy.get();

                eventManager->addEvent(
                    [this, hitEnemy]()
                    {
                        if (hitEnemy->isActive())
                        {
                            *gameOver = true;
                        }
                    }
                );
            }
        }
    );
}