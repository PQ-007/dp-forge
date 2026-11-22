#include "map.h"
#include "art.h"
#include "config.h"

Map LoadLevel1() {
    Map m;
    m.rows = {          // 18 × 10 нүд
        "..................",
        "..gggg......E.....",
        ".gggggggg..ggg....",
        ".ggggggggggggg1g..",
        ".gggCggg2ggggggg..",
        ".ggggggggggg.ggg..",
        "..gTgggTgg...ggT..",
        "...gggggg....gg...",
        ".....gg.....w.....",
        "..................",
    };
    return m;
}

char At(const Map& m, int r, int c) {
    if (r < 0 || r >= (int)m.rows.size() || c < 0 || c >= (int)m.rows[r].size()) return '.';
    return m.rows[r][c];
}
bool IsLand(const Map& m, int r, int c)  { char t = At(m, r, c); return t != '.' && t != 'w'; }
bool IsHigh(const Map& m, int r, int c)  { return At(m, r, c) == 'H'; }
bool IsCliff(const Map& m, int r, int c) { return !IsHigh(m, r, c) && IsHigh(m, r - 1, c); }

Vector2 TileCenter(int r, int c) { return { c * TILE + TILE / 2.0f, r * TILE + TILE / 2.0f }; }
Vector2 TileFeet(int r, int c)   { return { c * TILE + TILE / 2.0f, r * TILE + TILE * 0.8f }; }

Vector2 FindTile(const Map& m, char ch) {
    for (int r = 0; r < (int)m.rows.size(); r++)
        for (int c = 0; c < (int)m.rows[r].size(); c++)
            if (m.rows[r][c] == ch) return TileFeet(r, c);
    return { -1, -1 };
}

std::vector<Vector2> PathWaypoints(const Map& m) {
    std::vector<Vector2> path;
    path.push_back(FindTile(m, 'E'));
    for (char d = '1'; d <= '9'; d++) {
        Vector2 p = FindTile(m, d);
        if (p.x >= 0) path.push_back(p);
    }
    path.push_back(FindTile(m, 'C'));
    return path;
}

std::vector<Vector2> TreeSpots(const Map& m) {
    std::vector<Vector2> spots;
    for (int r = 0; r < (int)m.rows.size(); r++)
        for (int c = 0; c < (int)m.rows[r].size(); c++)
            if (m.rows[r][c] == 'T') spots.push_back(TileFeet(r, c));
    return spots;
}

// AUTOTILE: 4 × 4 блок = хөршийн 16 хослол (lessons/week03/06_tiny_swords-ийг үз)
static int Pick(bool before, bool after) {
    if (!before && after) return 0;
    if (before && after)  return 1;
    if (before && !after) return 2;
    return 3;
}
static void DrawTile(int col, int row, int c, int r) {
    Rectangle src = { (float)col * TILE, (float)row * TILE, TILE, TILE };
    DrawTextureRec(art.tileset, src, { (float)c * TILE, (float)r * TILE }, WHITE);
}

void DrawMapGround(const Map& m) {
    const int rows = (int)m.rows.size(), cols = (int)m.rows[0].size();
    const int frame = AnimFrame();

    ClearBackground(Color{ 71, 171, 169, 255 });                       // L0: ус
    for (int r = 0; r < rows; r++)                                      // L1: усан чулуу
        for (int c = 0; c < cols; c++)
            if (At(m, r, c) == 'w') DrawSheet(art.waterRock, frame + c, { c * TILE + 32.0f, r * TILE + 48.0f });
    for (int r = 0; r < rows; r++)                                      // L2: эргийн хөөс
        for (int c = 0; c < cols; c++)
            if (IsLand(m, r, c)) DrawSheet(art.foam, frame + r + c, { c * TILE + 32.0f, r * TILE + 64.0f });
    for (int r = 0; r < rows; r++)                                      // L3: газар
        for (int c = 0; c < cols; c++)
            if (IsLand(m, r, c))
                DrawTile(Pick(IsLand(m, r, c - 1), IsLand(m, r, c + 1)),
                         Pick(IsLand(m, r - 1, c), IsLand(m, r + 1, c)), c, r);
    for (int r = 0; r < rows; r++)                                      // L4: өндөрлөгийн сүүдэр
        for (int c = 0; c < cols; c++)
            if (IsHigh(m, r, c) || IsCliff(m, r, c)) DrawTexture(art.shadow, c * TILE - 64, r * TILE - 48, WHITE);
    for (int r = 0; r < rows; r++)                                      // L5: өндөрлөг, хадан хана
        for (int c = 0; c < cols; c++) {
            if (IsHigh(m, r, c))
                DrawTile(5 + Pick(IsHigh(m, r, c - 1), IsHigh(m, r, c + 1)),
                         Pick(IsHigh(m, r - 1, c), IsHigh(m, r + 1, c)), c, r);
            else if (IsCliff(m, r, c))
                DrawTile(5 + Pick(IsCliff(m, r, c - 1), IsCliff(m, r, c + 1)), IsLand(m, r, c) ? 4 : 5, c, r);
        }
}

void DrawMapDebug(const Map& m, const std::vector<Vector2>& path) {
    for (int r = 0; r < (int)m.rows.size(); r++)
        for (int c = 0; c < (int)m.rows[r].size(); c++) {
            DrawRectangleLines(c * TILE, r * TILE, TILE, TILE, Fade(BLACK, 0.25f));
            DrawText(TextFormat("%c", m.rows[r][c]), c * TILE + 26, r * TILE + 20, 24, Fade(BLACK, 0.6f));
        }
    for (int i = 0; i + 1 < (int)path.size(); i++) {                    // дайсны зам
        DrawLineEx(path[i], path[i + 1], 3, RED);
        DrawCircleV(path[i], 6, RED);
    }
}
