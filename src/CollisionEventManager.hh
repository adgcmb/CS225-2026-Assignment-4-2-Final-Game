#pragma once

#include "EventManager.hh"
#include <vector>
#include <memory>

class Player;
class Enemy;
class Bullet;

class CollisionEventManager
{
private:
    std::vector<std::unique_ptr<Enemy>>* enemies;
    std::vector<std::unique_ptr<Bullet>>* bullets;

    Player* player;
    EventManager* eventManager;
    bool* gameOver;

public:
    CollisionEventManager(std::vector<std::unique_ptr<Enemy>>* enemies, std::vector<std::unique_ptr<Bullet>>* bullets, Player* player, EventManager* eventManager, bool* gameOver)
        : enemies(enemies), bullets(bullets), player(player), eventManager(eventManager), gameOver(gameOver) {}

    void update();
};