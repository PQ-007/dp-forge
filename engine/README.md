# engine/ — дахин ашиглагдах блокууд (багш)

Хэд хэдэн хичээлд хэрэглэгддэг код. `engine/` доторх бүх `.cpp` нэг сан (library) болж, `lessons/`-д холбогдоно.

| Долоо хоног | Файл | Юу хийдэг |
|---|---|---|
| 3 | `physics.h` | `Body` (тэгш өнцөгт + хурд), `MoveAndCollide()`: таталцал + AABB мөргөлдөөн |
| 3 | `tilemap.h` | Түвшинг текстээр: `SolidRects()`, `TileCenters()`, `DrawTileMap()` |

## Ашиглах

```cpp
#include "physics.h"
#include "tilemap.h"

Body p = { { 100, 300, 32, 48 }, { 0, 0 }, false };   // loop-ийн өмнө
...
MoveAndCollide(p, dt, 1800.0f, solids);               // UPDATE
if (p.onGround && IsKeyPressed(KEY_SPACE)) p.vel.y = -700.0f;
```

Бүтэн жишээ: `lessons/week03/05_tilemap/main.cpp`.

**Энэ хавтсыг бүү засаарай.** Багшийн шинэчлэл татахад conflict гарна.
