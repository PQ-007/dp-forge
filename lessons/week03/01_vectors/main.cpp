// Алхам 1: Vector2 — байрлал ба хурдыг (x, y) хос тоогоор
//
// raymath.h (raylib-д багтсан) векторын функцууд:
//   Vector2Add(a, b)       a + b
//   Vector2Subtract(a, b)  a - b      (b-ээс a руу чиглэсэн вектор)
//   Vector2Scale(v, k)     v × k      (уртыг k дахин)
//   Vector2Length(v)       √(x² + y²) (Пифагор!)
//   Vector2Normalize(v)    урт нь 1 болно → зөвхөн ЧИГЛЭЛ үлдэнэ
//
// Бөмбөг хулгана руу ТОГТМОЛ хурдтай явна.

#include "raylib.h"
#include "raymath.h"

int main() {
    InitWindow(800, 450, "DP club - Week 3: Vectors");
    SetTargetFPS(60);

    Vector2 ball  = { 400, 225 };   // байрлал
    float   speed = 200.0f;         // пиксел / секунд

    while (!WindowShouldClose()) {
        float dt    = GetFrameTime();
        Vector2 mouse = GetMousePosition();

        // 1) Чиглэл = очих газар - одоо байгаа газар
        Vector2 toMouse = Vector2Subtract(mouse, ball);
        float   dist    = Vector2Length(toMouse);

        // 2) Normalize → чиглэл (урт = 1)
        // 3) чиглэл × хурд × dt → энэ frame-д явах зай
        if (dist > 2.0f) {
            Vector2 dir = Vector2Normalize(toMouse);
            ball = Vector2Add(ball, Vector2Scale(dir, speed * dt));
        }

        BeginDrawing();
            ClearBackground(RAYWHITE);
            DrawLineEx(ball, mouse, 2, LIGHTGRAY);       // бөмбөгөөс хулгана руу вектор
            DrawCircleV(ball, 20, MAROON);
            DrawCircleV(mouse, 5, DARKBLUE);
            DrawText(TextFormat("toMouse = (%.0f, %.0f)", toMouse.x, toMouse.y), 10, 10, 20, DARKGRAY);
            DrawText(TextFormat("length  = %.1f px", dist), 10, 35, 20, DARKGRAY);
            DrawText("Move the mouse", 10, 420, 20, GRAY);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}

// Туршаад үз:
//  - Vector2Normalize-г устгаад toMouse-г шууд ашиглавал юу болох вэ? (хол бол хурдан, ойр бол удаан)
//  - speed-ийг 600 болго.
//  - Хулганы зүүн товч дарахад л явдаг болго: IsMouseButtonDown(MOUSE_BUTTON_LEFT)
