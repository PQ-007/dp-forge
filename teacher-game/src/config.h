#pragma once
// Арлын хамгаалалт — бүх тоо нэг дор. Тоглоомын «мэдрэмж»-ийг эндээс тааруулна.

// ===== Дэлгэц ба map =====
constexpr int   TILE       = 64;                  // нэг нүд (пиксел), Tiny Swords-ийн хэмжээ
constexpr int   MAP_COLS   = 18;
constexpr int   MAP_ROWS   = 10;
constexpr int   SCREEN_W   = MAP_COLS * TILE;     // 1152
constexpr int   SCREEN_H   = MAP_ROWS * TILE;     // 640
constexpr int   TARGET_FPS = 60;

// ===== Дайсан (улаан дайчин) =====
constexpr float ENEMY_SPEED = 70.0f;              // пиксел / секунд
constexpr float SPAWN_EVERY = 1.5f;               // хэдэн секунд тутам шинэ дайсан гарах
