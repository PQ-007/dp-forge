// Алхам 6: Жинхэнэ зурагтай tile map (Tiny Swords tileset)
//
// 05_tilemap-д '#' бүрийг нэг өнгийн дөрвөлжин болгож зурсан.
// Жинхэнэ тоглоомд нүд бүрийг TILESET зурагнаас хайчилж зурна:
//
//   Tilemap_color1.png = 9 × 6 нүд, нэг нүд 64 × 64 пиксел
//   DrawTextureRec(tileset, { багана*64, мөр*64, 64, 64 }, байрлал, WHITE)
//
// Гол санаа: AUTOTILE. Газрын нүд бүр хөршөө (дээд, доод, зүүн, баруун) харж
// ирмэгтэй эсэхээ өөрөө сонгоно. Та '#' тавихад л ирмэг нь зөв гарна.
//
//   '.' ус    'g' газар    'H' өндөрлөг (хад)    'P' тоглогч эхлэх
//   'T' мод   'b' бут      'r' чулуу    'S' хонь    'w' усан дахь чулуу
//
// WASD / сум: хөдлөх    F1: grid ба тэмдэгтүүдийг харах
// Зураг: Pixel Frog — Tiny Swords (Free Pack)

#include "raylib.h"
#include "raymath.h"
#include <algorithm>
#include <string>
#include <vector>

// Зургийн хавтас. CMake (lessons/week03/CMakeLists.txt) бүтэн замыг өгнө.
#ifndef ASSETS_DIR
#define ASSETS_DIR "lessons/week03/06_tiny_swords/assets/"
#endif

const int TILE = 64;

// 18 × 10 нүд → 1152 × 640 цонх
std::vector<std::string> MAP = {
    "..................",
    "..ggggg.....w.....",
    ".gHHHHgg...ggg....",
    ".gHHHHTg..gggbg...",
    ".ggggggg..gSggg...",
    "..gTgbggggggggg.w.",
    "..ggggrg..ggTggg..",
    "...gPgg....gggg...",
    ".w..gg......gg....",
    "..................",
};
const int ROWS = (int)MAP.size();
const int COLS = (int)MAP[0].size();

char At(int r, int c) {                       // газрын гадна = ус
    if (r < 0 || r >= ROWS || c < 0 || c >= COLS) return '.';
    return MAP[r][c];
}
bool IsLand(int r, int c) { char t = At(r, c); return t != '.' && t != 'w'; }
bool IsHigh(int r, int c) { return At(r, c) == 'H'; }
bool IsCliff(int r, int c) { return !IsHigh(r, c) && IsHigh(r - 1, c); }   // өндөрлөгийн доод нүд

// AUTOTILE: tileset-ийн 4 × 4 блок нь хөршийн 16 хослолыг бүгдийг агуулна.
//   багана: зүүн/баруун хөрш     мөр: дээд/доод хөрш
//   0 = зөвхөн нөгөө талдаа хөрштэй, 1 = хоёр талдаа, 2 = зөвхөн энэ талдаа, 3 = хөршгүй
int Pick(bool before, bool after) {
    if (!before && after) return 0;
    if (before && after)  return 1;
    if (before && !after) return 2;
    return 3;
}
Rectangle AutoTile(bool up, bool down, bool left, bool right, int blockCol) {
    int col = blockCol + Pick(left, right);
    int row = Pick(up, down);
    return { (float)col * TILE, (float)row * TILE, TILE, TILE };
}

// Sprite sheet: олон frame нэг зурагт хажуу хажуудаа. feetY = frame доторх хөлний өндөр.
struct Sheet {
    Texture2D tex;
    int frames;
    float feetY;
};
Sheet LoadSheet(const char* path, int frames, float feetY) {
    return { LoadTexture(path), frames, feetY };
}
void DrawSheet(const Sheet& s, int frame, Vector2 feet, bool flip = false) {
    float fw = (float)s.tex.width / s.frames;
    Rectangle src = { (frame % s.frames) * fw, 0, flip ? -fw : fw, (float)s.tex.height };
    DrawTextureRec(s.tex, src, { feet.x - fw / 2, feet.y - s.feetY }, WHITE);
}

// Y-sort: доор байгаа (хөл нь доор) зүйл урд зурагдана
struct Thing {
    const Sheet* sheet;
    Vector2 feet;
    int frameOffset;
};

bool Walkable(Vector2 p) {
    int c = (int)(p.x / TILE), r = (int)(p.y / TILE);
    return IsLand(r, c) && !IsHigh(r, c) && !IsCliff(r, c) && At(r, c) != 'T';
}

int main() {
    InitWindow(COLS * TILE, ROWS * TILE, "DP club - Week 3: Tiny Swords tile map");
    SetTargetFPS(60);

    Texture2D tileset = LoadTexture(ASSETS_DIR "Terrain/Tileset/Tilemap_color1.png");
    Texture2D shadow  = LoadTexture(ASSETS_DIR "Terrain/Tileset/Shadow.png");
    Sheet foam   = LoadSheet(ASSETS_DIR "Terrain/Tileset/Water Foam.png", 16, 128);
    Sheet tree   = LoadSheet(ASSETS_DIR "Terrain/Resources/Wood/Trees/Tree1.png", 8, 241);
    Sheet bush   = LoadSheet(ASSETS_DIR "Terrain/Decorations/Bushes/Bushe1.png", 8, 79);
    Sheet rock   = LoadSheet(ASSETS_DIR "Terrain/Decorations/Rocks/Rock1.png", 1, 51);
    Sheet wrock  = LoadSheet(ASSETS_DIR "Terrain/Decorations/Rocks in the Water/Water Rocks_01.png", 16, 48);
    Sheet sheep  = LoadSheet(ASSETS_DIR "Terrain/Resources/Meat/Sheep/Sheep_Idle.png", 6, 84);
    Sheet idle   = LoadSheet(ASSETS_DIR "Units/Blue Units/Pawn/Pawn_Idle.png", 8, 135);
    Sheet run    = LoadSheet(ASSETS_DIR "Units/Blue Units/Pawn/Pawn_Run.png", 6, 135);
    const Color WATER = { 71, 171, 169, 255 };

    // Газрын зүйлс (мод, бут …): нэг удаа map-аас уншина
    std::vector<Thing> things;
    Vector2 player = { 0, 0 };
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            Vector2 feet = { c * TILE + TILE / 2.0f, r * TILE + TILE * 0.8f };   // нүдний доод хэсэг
            int offset = r * 7 + c * 3;                                          // бүгд зэрэг хөдлөхгүй
            switch (MAP[r][c]) {
                case 'T': things.push_back({ &tree,  feet, offset }); break;
                case 'b': things.push_back({ &bush,  feet, offset }); break;
                case 'r': things.push_back({ &rock,  feet, 0 });      break;
                case 'S': things.push_back({ &sheep, feet, offset }); break;
                case 'P': player = feet;                              break;
            }
        }
    }

    bool facingLeft = false;
    bool debug = false;

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        int frame = (int)(GetTime() * 10);        // секундэд 10 frame анимэйшн

        // 1) INPUT: WASD → чиглэл (Normalize: ташуу явахад хурдгүй болно)
        if (IsKeyPressed(KEY_F1)) debug = !debug;
        Vector2 dir = { 0, 0 };
        if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) dir.x += 1;
        if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT))  dir.x -= 1;
        if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN))  dir.y += 1;
        if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP))    dir.y -= 1;
        bool moving = Vector2Length(dir) > 0;
        if (moving) dir = Vector2Normalize(dir);
        if (dir.x != 0) facingLeft = dir.x < 0;

        // 2) UPDATE: тэнхлэг тус бүрээр (04_platforms шиг). Ус, хад руу орохгүй.
        Vector2 step = Vector2Scale(dir, 220.0f * dt);
        if (Walkable({ player.x + step.x, player.y })) player.x += step.x;
        if (Walkable({ player.x, player.y + step.y })) player.y += step.y;

        // 3) DRAW: давхаргаар (layer) доороос дээш
        BeginDrawing();
            ClearBackground(WATER);                                   // L0: ус

            for (int r = 0; r < ROWS; r++)                            // L1: усан дахь чулуу
                for (int c = 0; c < COLS; c++)
                    if (MAP[r][c] == 'w')
                        DrawSheet(wrock, frame + c, { c * TILE + 32.0f, r * TILE + 48.0f });

            for (int r = 0; r < ROWS; r++)                            // L2: эргийн хөөс (газрын доор)
                for (int c = 0; c < COLS; c++)
                    if (IsLand(r, c))
                        DrawSheet(foam, frame + r + c, { c * TILE + 32.0f, r * TILE + 64.0f });   // 192 px, нүдний төвд

            for (int r = 0; r < ROWS; r++)                            // L3: газар (autotile)
                for (int c = 0; c < COLS; c++)
                    if (IsLand(r, c)) {
                        Rectangle src = AutoTile(IsLand(r - 1, c), IsLand(r + 1, c), IsLand(r, c - 1), IsLand(r, c + 1), 0);
                        DrawTextureRec(tileset, src, { (float)c * TILE, (float)r * TILE }, WHITE);
                    }

            for (int r = 0; r < ROWS; r++)                            // L4: өндөрлөгийн сүүдэр
                for (int c = 0; c < COLS; c++)
                    if (IsHigh(r, c) || IsCliff(r, c))
                        DrawTexture(shadow, c * TILE - 64, r * TILE - 64 + 16, WHITE);

            for (int r = 0; r < ROWS; r++)                            // L5: өндөрлөг + хадан хана
                for (int c = 0; c < COLS; c++) {
                    if (IsHigh(r, c)) {
                        Rectangle src = AutoTile(IsHigh(r - 1, c), IsHigh(r + 1, c), IsHigh(r, c - 1), IsHigh(r, c + 1), 5);
                        DrawTextureRec(tileset, src, { (float)c * TILE, (float)r * TILE }, WHITE);
                    } else if (IsCliff(r, c)) {
                        int col = 5 + Pick(IsCliff(r, c - 1), IsCliff(r, c + 1));
                        int row = IsLand(r, c) ? 4 : 5;                 // газар дээр / усан дээр
                        Rectangle src = { (float)col * TILE, (float)row * TILE, TILE, TILE };
                        DrawTextureRec(tileset, src, { (float)c * TILE, (float)r * TILE }, WHITE);
                    }
                }

            // L6: мод, бут, хонь, тоглогч — хөлөөрөө эрэмбэлж зурна (Y-sort)
            std::vector<Thing> sorted = things;
            sorted.push_back({ moving ? &run : &idle, player, 0 });
            std::sort(sorted.begin(), sorted.end(),
                      [](const Thing& a, const Thing& b) { return a.feet.y < b.feet.y; });
            for (const Thing& t : sorted) {
                bool isPlayer = (t.sheet == &run || t.sheet == &idle);
                DrawSheet(*t.sheet, frame + t.frameOffset, t.feet, isPlayer && facingLeft);
            }

            if (debug) {                                              // F1: map-ийн текстийг харуулна
                for (int r = 0; r < ROWS; r++)
                    for (int c = 0; c < COLS; c++) {
                        DrawRectangleLines(c * TILE, r * TILE, TILE, TILE, Fade(BLACK, 0.3f));
                        DrawText(TextFormat("%c", MAP[r][c]), c * TILE + 26, r * TILE + 20, 24, BLACK);
                    }
                DrawCircleV(player, 4, RED);                          // хөлний цэг
            }
            DrawText("WASD: move   F1: show the text map", 10, ROWS * TILE - 28, 20, RAYWHITE);
        EndDrawing();
    }

    UnloadTexture(tileset);
    UnloadTexture(shadow);
    for (Sheet* s : { &foam, &tree, &bush, &rock, &wrock, &sheep, &idle, &run }) UnloadTexture(s->tex);
    CloseWindow();
    return 0;
}

// Туршаад үз:
//  - MAP-д 'g' нэм, устга: ирмэг нь өөрөө зөв болох уу? (autotile)
//  - 'H'-ийн том хад зур. Доор нь 'g' байх ёстой (хадан хана тэнд зурагдана).
//  - Tilemap_color1.png-г color3 болгож өнгийг соль.
//  - Y-sort-ийг (std::sort) устгавал модны ард/урд ороход юу болох вэ?
