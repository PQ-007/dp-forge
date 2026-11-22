// Алхам 5: Түвшинг текстээр зурах (tile map) + engine/
//
//   '#' = хатуу блок   '.' = хоосон   'P' = тоглогч эхлэх   'C' = зоос
//
// 4-р алхмын мөргөлдөөнийг engine/physics-д, түвшнийг engine/tilemap-д хийсэн.
// Тиймээс энэ файл богино. Та ч өөрийн тоглоомдоо #include хийж ашиглаж болно.
//
// A/D: хөдлөх    SPACE: үсрэх    R: дахин эхлэх

#include "raylib.h"
#include "physics.h"   // engine/physics.h
#include "tilemap.h"   // engine/tilemap.h

int main() {
    const float GRAVITY    = 1800.0f;
    const float JUMP_SPEED = 720.0f;
    const float MOVE_SPEED = 260.0f;
    const float COIN_R     = 10.0f;

    // 20 × 11 нүд, нүд бүр 40 px → 800 × 440
    TileMap map = { {
        "....................",
        "....................",
        "................C...",
        "..............####..",
        "....................",
        "........C...........",
        "......#####.........",
        "..................#.",
        "..P..........C....#.",
        "...........#####..#.",
        "####################",
    }, 40.0f };

    InitWindow(800, 450, "DP club - Week 3: Tile map");
    SetTargetFPS(60);

    std::vector<Rectangle> solids = SolidRects(map);
    Vector2 start = TileCenters(map, 'P')[0];

    // Зоос: байрлал + авсан эсэх
    std::vector<Vector2> coins = TileCenters(map, 'C');
    std::vector<bool>    taken(coins.size(), false);
    int score = 0;

    Body p = { { start.x - 16, start.y - 28, 32, 48 }, { 0, 0 }, false };

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();

        // 1) INPUT
        float dir = 0.0f;
        if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) dir += 1.0f;
        if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT))  dir -= 1.0f;
        p.vel.x = dir * MOVE_SPEED;
        if (p.onGround && IsKeyPressed(KEY_SPACE)) p.vel.y = -JUMP_SPEED;
        if (IsKeyPressed(KEY_R) || p.box.y > 450) {
            p = { { start.x - 16, start.y - 28, 32, 48 }, { 0, 0 }, false };
        }

        // 2) UPDATE
        MoveAndCollide(p, dt, GRAVITY, solids);          // ← engine/ бүгдийг хийнэ

        for (int i = 0; i < (int)coins.size(); i++) {
            if (!taken[i] && CheckCollisionCircleRec(coins[i], COIN_R, p.box)) {
                taken[i] = true;
                score++;
            }
        }

        // 3) DRAW
        BeginDrawing();
            ClearBackground(Color{ 30, 30, 60, 255 });
            DrawTileMap(map, Color{ 90, 70, 140, 255 });
            for (int i = 0; i < (int)coins.size(); i++) {
                if (!taken[i]) DrawCircleV(coins[i], COIN_R, GOLD);
            }
            DrawRectangleRec(p.box, SKYBLUE);
            DrawText(TextFormat("Coins: %d / %d", score, (int)coins.size()), 10, 10, 20, GOLD);
            if (score == (int)coins.size()) DrawText("YOU WIN!", 330, 200, 40, GOLD);
            DrawText("A/D: move   SPACE: jump   R: restart", 10, 420, 20, RAYWHITE);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}

// Туршаад үз:
//  - map-ийн мөрүүдийг засаж өөрийн түвшнийг зур. ('#' нэм, 'C' нэм)
//  - 'X' = өргөс (хүрвэл R дарсан шиг эхэнд нь буцна) нэм. TileCenters(map, 'X') ашигла.
//  - map.tile-ийг 32 болговол юу болох вэ?
