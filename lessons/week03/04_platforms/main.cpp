// Алхам 4: Платформ ба мөргөлдөөн (AABB)
//
// AABB = тэнхлэгтэй зэрэгцээ тэгш өнцөгт (эргэлдэггүй хайрцаг).
// CheckCollisionRecs(a, b) = хоёр тэгш өнцөгт давхцаж байна уу?
//
// Арга (тэнхлэг тус бүрээр):
//   1) X-ээр хөдөлгө → хананд орсон бол хананы хажууд буцааж тавь
//   2) Y-ээр хөдөлгө → газарт орсон бол дээр нь тавь (onGround = true)
//                      таазанд орсон бол доор нь тавь
//
// A/D: хөдлөх    SPACE: үсрэх    F1: хайрцгуудыг харуулах

#include "raylib.h"

// Хөдөлдөг биет: тэгш өнцөгт + хурд
struct Body {
    Rectangle box;       // зүүн дээд булан + өргөн, өндөр
    Vector2   vel;       // хурд (px/s)
    bool      onGround;  // ямар нэг юман дээр зогсож байна уу
};

int main() {
    const int   screenW    = 800;
    const int   screenH    = 450;
    const float GRAVITY    = 1800.0f;
    const float JUMP_SPEED = 700.0f;
    const float MOVE_SPEED = 260.0f;

    InitWindow(screenW, screenH, "DP club - Week 3: Platforms");
    SetTargetFPS(60);

    // Хатуу зүйлс: газар, платформ, хайрцаг
    Rectangle solids[] = {
        {   0, 400, 800, 50 },   // газар
        { 150, 310, 160, 20 },
        { 380, 240, 140, 20 },
        { 580, 170, 160, 20 },
        { 690, 330,  60, 70 },   // хайрцаг
    };
    const int N = sizeof(solids) / sizeof(solids[0]);

    Body p = { { 60, 300, 32, 48 }, { 0, 0 }, false };
    bool debug = true;

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        if (dt > 1.0f / 30) dt = 1.0f / 30;    // цонх чирэхэд dt огцом томрохоос сэргийлнэ

        // 1) INPUT
        if (IsKeyPressed(KEY_F1)) debug = !debug;
        float dir = 0.0f;
        if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) dir += 1.0f;
        if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT))  dir -= 1.0f;
        p.vel.x = dir * MOVE_SPEED;
        if (p.onGround && IsKeyPressed(KEY_SPACE)) p.vel.y = -JUMP_SPEED;

        // 2) UPDATE
        p.vel.y += GRAVITY * dt;

        // 2a) X тэнхлэг
        p.box.x += p.vel.x * dt;
        for (int i = 0; i < N; i++) {
            if (!CheckCollisionRecs(p.box, solids[i])) continue;
            if (p.vel.x > 0)      p.box.x = solids[i].x - p.box.width;   // баруун тийш явж байсан
            else if (p.vel.x < 0) p.box.x = solids[i].x + solids[i].width;
            p.vel.x = 0;
        }

        // 2b) Y тэнхлэг
        p.box.y += p.vel.y * dt;
        p.onGround = false;
        for (int i = 0; i < N; i++) {
            if (!CheckCollisionRecs(p.box, solids[i])) continue;
            if (p.vel.y > 0) {                                           // унаж байсан → дээр нь буув
                p.box.y = solids[i].y - p.box.height;
                p.onGround = true;
            } else if (p.vel.y < 0) {                                    // толгойгоо цохив
                p.box.y = solids[i].y + solids[i].height;
            }
            p.vel.y = 0;
        }

        // Дэлгэцээс гарвал
        if (p.box.x < 0) p.box.x = 0;
        if (p.box.x > screenW - p.box.width) p.box.x = screenW - p.box.width;
        if (p.box.y > screenH) p.box = { 60, 300, 32, 48 };

        // 3) DRAW
        BeginDrawing();
            ClearBackground(Color{ 30, 30, 60, 255 });
            for (int i = 0; i < N; i++) DrawRectangleRec(solids[i], Color{ 90, 70, 140, 255 });
            DrawRectangleRec(p.box, SKYBLUE);

            if (debug) {
                for (int i = 0; i < N; i++) DrawRectangleLinesEx(solids[i], 2, YELLOW);
                DrawRectangleLinesEx(p.box, 2, p.onGround ? GREEN : RED);
                DrawText(TextFormat("onGround: %s", p.onGround ? "true" : "false"), 10, 10, 20, RAYWHITE);
                DrawText(TextFormat("vel = (%.0f, %.0f)", p.vel.x, p.vel.y), 10, 35, 20, RAYWHITE);
            }
            DrawText("A/D: move   SPACE: jump   F1: debug", 10, 420, 20, RAYWHITE);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}

// Туршаад үз:
//  - solids-д өөрийн платформ нэм.
//  - X ба Y-г нэг дор хөдөлгөвөл (2a, 2b-г нийлүүлбэл) ямар алдаа гарах вэ?
//  - Хөдөлдөг платформ: нэг платформын x-ийг sin(GetTime())-ээр хөдөлгө.
