// Арлын хамгаалалт — багшийн жишээ тоглоом (Tiny Swords, tower defense)
//
// Улаан арми эрэг дээр буугаад цайз руу алхана. Цайзаа хамгаал.
// Долоо хоног бүр нэг хэсэг нэмэгдэнэ (PLAN.md):
//   W3: map, дайсан замаар алхана, дарж устгана   <- одоо энд
//   W4: цайз ба дайсны амь, цамхаг, алт, хадгалах файл
//   W5: state machine (цэс, давалгаа, дайсны төлөв)
//   W6: BFS — дайсан замаа өөрөө олно
//   W7: behavior tree — хамгаалагч цэргүүд
//   W8: bot тэмцээн

#include "raylib.h"
#include "config.h"
#include "art.h"
#include "map.h"
#include "enemy.h"
#include <vector>

static void DrawWorld(const Map& map, const std::vector<Vector2>& trees, Vector2 castle,
                      const std::vector<Enemy>& enemies) {
    DrawMapGround(map);

    // Мод, цайз, дайснууд: хөлийн y-ээр эрэмбэлж зурна (Y-sort)
    std::vector<Sprite> sprites;
    for (int i = 0; i < (int)trees.size(); i++)
        sprites.push_back({ trees[i], &art.tree, AnimFrame() + i * 3, false, WHITE });
    sprites.push_back({ castle, &art.castle, 0, false, WHITE });
    for (const Enemy& e : enemies) sprites.push_back(EnemySprite(e));
    DrawSprites(sprites);
}

int main() {
    InitWindow(SCREEN_W, SCREEN_H, "DP club - Island Defense (teacher game)");
    SetTargetFPS(TARGET_FPS);
    LoadArt();

    // Түвшин: текстээс map, дайсны зам, мод, цайзыг олно
    Map                  map    = LoadLevel1();
    std::vector<Vector2> path   = PathWaypoints(map);     // E → 1 → 2 … → C
    std::vector<Vector2> trees  = TreeSpots(map);
    Vector2              castle = FindTile(map, 'C');

    std::vector<Enemy> enemies;
    float spawnTimer = 0.0f;
    int   spawned    = 0;
    bool  debug      = false;

    // ===== GAME LOOP =====
    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        if (dt > 1.0f / 20) dt = 1.0f / 20;          // цонх чирэхэд огцом үсрэхээс сэргийлнэ

        // 1) INPUT
        if (IsKeyPressed(KEY_F1)) debug = !debug;
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {   // дайсан дээр дарвал устгана (W4: цамхаг)
            Vector2 mouse = GetMousePosition();
            for (Enemy& e : enemies)
                if (e.alive && CheckCollisionPointRec(mouse, EnemyBox(e))) { e.alive = false; break; }
        }

        // 2) UPDATE
        spawnTimer -= dt;                                // SPAWN_EVERY секунд тутам нэг дайсан
        if (spawnTimer <= 0) {
            enemies.push_back(MakeEnemy(path[0], spawned++));
            spawnTimer = SPAWN_EVERY;
        }
        for (Enemy& e : enemies) UpdateEnemy(e, path, dt);

        std::vector<Enemy> alive;                        // устгагдсан, цайзад орсныг хасна
        for (const Enemy& e : enemies) if (e.alive) alive.push_back(e);
        enemies = alive;

        // 3) DRAW
        BeginDrawing();
            DrawWorld(map, trees, castle, enemies);
            if (debug) {
                DrawMapDebug(map, path);
                for (const Enemy& e : enemies) DrawRectangleLinesEx(EnemyBox(e), 2, YELLOW);
            }
            DrawText("Click enemies to remove them   F1: debug", 10, SCREEN_H - 28, 20, RAYWHITE);
        EndDrawing();
    }

    UnloadArt();
    CloseWindow();
    return 0;
}
