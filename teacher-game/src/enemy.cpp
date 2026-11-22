#include "enemy.h"
#include "config.h"
#include "raymath.h"

Enemy MakeEnemy(Vector2 spawn, int id) {
    Enemy e;
    e.pos        = spawn;
    e.target     = 1;                    // path[0] = гарах цэг, дараагийнх руу явна
    e.alive      = true;
    e.facingLeft = true;
    e.animOffset = id * 2;
    return e;
}

void UpdateEnemy(Enemy& e, const std::vector<Vector2>& path, float dt) {
    if (!e.alive) return;

    // Дараагийн цэг рүү: чиглэл = очих - одоо  (Долоо хоног 3: вектор)
    Vector2 goal   = path[e.target];
    Vector2 toGoal = Vector2Subtract(goal, e.pos);
    float   dist   = Vector2Length(toGoal);
    float   step   = ENEMY_SPEED * dt;

    if (dist <= step) {                  // хүрлээ → дараагийн цэг
        e.pos = goal;
        e.target++;
        if (e.target >= (int)path.size()) e.alive = false;   // цайзад орлоо (W4: цайз амь алдана)
        return;
    }
    Vector2 dir = Vector2Normalize(toGoal);
    e.pos = Vector2Add(e.pos, Vector2Scale(dir, step));
    if (dir.x != 0) e.facingLeft = dir.x < 0;
}

Rectangle EnemyBox(const Enemy& e) {
    return { e.pos.x - 22, e.pos.y - 64, 44, 64 };
}

Sprite EnemySprite(const Enemy& e) {
    return { e.pos, &art.enemyRun, AnimFrame() + e.animOffset, e.facingLeft, WHITE };
}
