// Алхам 2: Таталцал = хурдатгал
//
//   хурд    += хурдатгал × dt      vel.y += GRAVITY * dt
//   байрлал += хурд × dt           pos   += vel * dt
//
// Хурдатгал хурдыг өөрчилнө, хурд байрлалыг өөрчилнө. Физикийн хичээлээс!
// SPACE: бөмбөгийг дахин шидэх

#include "raylib.h"
#include "raymath.h"
#include <cmath>

int main() {
    const int   screenW = 800;
    const int   screenH = 450;
    const float GROUND  = 400.0f;    // газрын өндөр
    const float GRAVITY = 1200.0f;   // пиксел / секунд²  (дэлхий дээр ≈ 9.8 м/с²)
    const float BOUNCE  = 0.7f;      // ойхдоо хурдны 70% үлдэнэ
    const float R       = 20.0f;     // бөмбөгний радиус

    InitWindow(screenW, screenH, "DP club - Week 3: Gravity");
    SetTargetFPS(60);

    Vector2 pos = { 100, 100 };
    Vector2 vel = { 150, 0 };        // баруун тийш 150 px/s

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();

        // INPUT
        if (IsKeyPressed(KEY_SPACE)) {
            pos = { 100, 100 };
            vel = { 250, -400 };     // хасах y = дээшээ (y доошоо өсдөг!)
        }

        // UPDATE
        vel.y += GRAVITY * dt;                       // 1) хурдатгал → хурд
        pos = Vector2Add(pos, Vector2Scale(vel, dt)); // 2) хурд → байрлал

        // 3) Газар: ойно
        if (pos.y > GROUND - R) {
            pos.y = GROUND - R;
            vel.y = -vel.y * BOUNCE;
            vel.x *= 0.98f;                          // газарт үрэлт
            if (std::fabs(vel.y) < 40.0f) vel.y = 0; // маш бага бол зогсооно
        }
        // 4) Хана: ойно
        if (pos.x > screenW - R) { pos.x = screenW - R; vel.x = -vel.x * BOUNCE; }
        if (pos.x < R)           { pos.x = R;           vel.x = -vel.x * BOUNCE; }

        // DRAW
        BeginDrawing();
            ClearBackground(RAYWHITE);
            DrawLine(0, (int)GROUND, screenW, (int)GROUND, DARKGRAY);
            DrawCircleV(pos, R, ORANGE);
            // Хурдны вектор: 0.2 дахин богиносгож зурна
            DrawLineEx(pos, Vector2Add(pos, Vector2Scale(vel, 0.2f)), 3, BLUE);
            DrawText(TextFormat("vel = (%.0f, %.0f) px/s", vel.x, vel.y), 10, 10, 20, DARKGRAY);
            DrawText("SPACE: throw again    blue line = velocity", 10, 420, 20, GRAY);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}

// Туршаад үз:
//  - GRAVITY-г 300 (сар) ба 3000 (Бархасбадь) болго.
//  - BOUNCE-г 1.0 болговол юу болох вэ? 1.1 бол?
//  - Цэнхэр шугам (хурд) дээд цэгтээ хүрэхэд ямар байна вэ?
