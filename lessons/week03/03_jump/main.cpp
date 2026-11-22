// Алхам 3: Үсрэлт
//
//   Газар дээр байхад л үсэрнэ:  vel.y = -JUMP_SPEED   (дээшээ = хасах!)
//   Дараа нь таталцал аажмаар буулгана.
//   Хамгийн өндөр цэг:  h = JUMP_SPEED² / (2 × GRAVITY)
//
// A/D эсвэл сум: хөдлөх    SPACE: үсрэх

#include "raylib.h"

int main() {
    const int   screenW    = 800;
    const int   screenH    = 450;
    const float GROUND     = 380.0f;
    const float GRAVITY    = 1800.0f;   // px/s²
    const float JUMP_SPEED = 700.0f;    // px/s
    const float MOVE_SPEED = 300.0f;    // px/s
    const float W = 40.0f, H = 56.0f;   // тоглогчийн хэмжээ

    InitWindow(screenW, screenH, "DP club - Week 3: Jump");
    SetTargetFPS(60);

    Vector2 pos = { screenW / 2.0f, GROUND };   // хөлийн доод төв
    Vector2 vel = { 0, 0 };
    bool onGround = true;

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();

        // 1) INPUT
        float dir = 0.0f;
        if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) dir += 1.0f;
        if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT))  dir -= 1.0f;
        vel.x = dir * MOVE_SPEED;

        if (onGround && IsKeyPressed(KEY_SPACE)) {
            vel.y = -JUMP_SPEED;      // дээш түлхэнэ
            onGround = false;
        }

        // 2) UPDATE
        vel.y += GRAVITY * dt;        // таталцал
        pos.x += vel.x * dt;
        pos.y += vel.y * dt;

        if (pos.y >= GROUND) {        // газарт буув
            pos.y = GROUND;
            vel.y = 0;
            onGround = true;
        }
        if (pos.x < W / 2)           pos.x = W / 2;
        if (pos.x > screenW - W / 2) pos.x = screenW - W / 2;

        // 3) DRAW
        float maxH = JUMP_SPEED * JUMP_SPEED / (2.0f * GRAVITY);   // онолын хамгийн өндөр

        BeginDrawing();
            ClearBackground(RAYWHITE);
            DrawRectangle(0, (int)GROUND, screenW, screenH - (int)GROUND, DARKGRAY);
            // Хамгийн өндөр цэгийн шугам (хөлний түвшин)
            DrawLine(0, (int)(GROUND - maxH), screenW, (int)(GROUND - maxH), LIGHTGRAY);
            DrawText(TextFormat("max jump = %.0f px", maxH), 10, (int)(GROUND - maxH) - 22, 18, GRAY);

            DrawRectangleRec({ pos.x - W / 2, pos.y - H, W, H }, onGround ? SKYBLUE : ORANGE);

            DrawText(TextFormat("vel.y = %.0f px/s", vel.y), 10, 10, 20, DARKGRAY);
            DrawText(onGround ? "onGround: true" : "onGround: false", 10, 35, 20, DARKGRAY);
            DrawText("A/D: move   SPACE: jump", 10, 420, 20, RAYWHITE);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}

// Туршаад үз:
//  - JUMP_SPEED, GRAVITY-г сольж үз. Саарал шугам (онол) ба жинхэнэ үсрэлт таарч байна уу?
//  - onGround шалгалтыг устгавал юу болох вэ? (агаарт дахин дахин үсэрнэ!)
//  - Давхар үсрэлт: агаарт нэг удаа дахин үсэрч болдог болго (int jumpsLeft).
