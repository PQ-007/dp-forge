# engine/ — тоглоомын суурь блокууд (багш)

Улирлын турш дахин ашиглагдах «барилгын блокууд». `engine/` доторх бүх `.cpp` нэг сан (library) болж, `lessons/` ба таны `game/`-д автоматаар холбогдоно.

| Долоо хоног | Файл | Юу хийдэг | Төлөв |
|---|---|---|---|
| 3 | `physics.h` | `Body` (тэгш өнцөгт + хурд), `MoveAndCollide()`: таталцал + AABB мөргөлдөөн | ✅ бэлэн |
| 3 | `tilemap.h` | Түвшинг текстээр: `SolidRects()`, `TileCenters()`, `DrawTileMap()` | ✅ бэлэн |
| 4 | `save.h` | Хадгалах / ачаалах | удахгүй |
| 5–7 | `ai/` | State machine, BFS / A*, behavior tree | удахгүй |
| 9–11 | `net/` | Сүлжээ: client / server | удахгүй |

## Ашиглах

Өөрийн `game/src/` дотор:

```cpp
#include "physics.h"
#include "tilemap.h"

Body p = { { 100, 300, 32, 48 }, { 0, 0 }, false };   // loop-ийн өмнө
...
MoveAndCollide(p, dt, 1800.0f, solids);               // UPDATE
if (p.onGround && IsKeyPressed(KEY_SPACE)) p.vel.y = -700.0f;
```

Бүтэн жишээ: `lessons/week03/05_tilemap/main.cpp`.

**Энэ хавтсыг бүү засаарай.** Өөрчлөх хэрэгтэй бол файлыг `game/src/` руу хуулж аваад тэнд засна (нэрийг нь `my_physics.h` гэх мэт болго).
