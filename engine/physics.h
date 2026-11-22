#pragma once
// engine/physics — таталцал ба тэгш өнцөгтийн мөргөлдөөн (Долоо хоног 3)
//
// Ашиглах:
//   #include "physics.h"
//   Body p = { { x, y, 32, 48 }, { 0, 0 }, false };
//   MoveAndCollide(p, dt, 1800.0f, solids);     // loop-ийн UPDATE хэсэгт
//   if (p.onGround && IsKeyPressed(KEY_SPACE)) p.vel.y = -700.0f;

#include "raylib.h"
#include <vector>

// Хөдөлдөг биет: тэгш өнцөгт + хурд
struct Body {
    Rectangle box;       // зүүн дээд булан + өргөн, өндөр
    Vector2   vel;       // хурд (пиксел / секунд)
    bool      onGround;  // ямар нэг юман дээр зогсож байна уу
};

// Таталцал нэмээд, X ба Y тэнхлэгээр тус тусад нь хөдөлгөнө.
// Хатуу тэгш өнцөгтэд (solids) орвол хажууд нь буцааж тавиад хурдыг 0 болгоно.
// Доош унаж байгаад ямар нэг юман дээр буувал b.onGround = true.
void MoveAndCollide(Body& b, float dt, float gravity, const std::vector<Rectangle>& solids);
