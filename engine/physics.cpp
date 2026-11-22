#include "physics.h"

void MoveAndCollide(Body& b, float dt, float gravity, const std::vector<Rectangle>& solids) {
    // Цонх чирэх зэргээр dt огцом томровол хананы дундуур гарчихна. Хязгаарлана.
    if (dt > 1.0f / 30) dt = 1.0f / 30;

    // 1) Таталцал → хурд
    b.vel.y += gravity * dt;

    // 2) X тэнхлэг
    b.box.x += b.vel.x * dt;
    for (const Rectangle& s : solids) {
        if (!CheckCollisionRecs(b.box, s)) continue;
        if (b.vel.x > 0)      b.box.x = s.x - b.box.width;   // баруун тийш явж байсан
        else if (b.vel.x < 0) b.box.x = s.x + s.width;       // зүүн тийш явж байсан
        b.vel.x = 0;
    }

    // 3) Y тэнхлэг
    b.box.y += b.vel.y * dt;
    b.onGround = false;
    for (const Rectangle& s : solids) {
        if (!CheckCollisionRecs(b.box, s)) continue;
        if (b.vel.y > 0) {                                    // унаж байсан → дээр нь буув
            b.box.y = s.y - b.box.height;
            b.onGround = true;
        } else if (b.vel.y < 0) {                             // толгойгоо цохив
            b.box.y = s.y + s.height;
        }
        b.vel.y = 0;
    }
}
