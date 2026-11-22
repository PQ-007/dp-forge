#pragma once
// Дайсан: улаан дайчин. Замын цэгээс цэг рүү алхаж цайз руу явна.
#include "raylib.h"
#include "art.h"
#include <vector>

struct Enemy {
    Vector2 pos;            // хөлийн цэг
    int     target;         // дараагийн замын цэгийн дугаар (path[target])
    bool    alive;          // false = устгагдсан эсвэл цайзад хүрсэн
    bool    facingLeft;
    int     animOffset;     // бүгд зэрэг алхахгүйн тулд
};

Enemy     MakeEnemy(Vector2 spawn, int id);
void      UpdateEnemy(Enemy& e, const std::vector<Vector2>& path, float dt);
Rectangle EnemyBox(const Enemy& e);                 // дарж онох тэгш өнцөгт (AABB)
Sprite    EnemySprite(const Enemy& e);              // Y-sort-д өгнө
