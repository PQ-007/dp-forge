#include "tilemap.h"

std::vector<Rectangle> SolidRects(const TileMap& map) {
    std::vector<Rectangle> out;
    for (int y = 0; y < (int)map.rows.size(); y++) {
        for (int x = 0; x < (int)map.rows[y].size(); x++) {
            if (map.rows[y][x] == '#') {
                out.push_back({ x * map.tile, y * map.tile, map.tile, map.tile });
            }
        }
    }
    return out;
}

std::vector<Vector2> TileCenters(const TileMap& map, char c) {
    std::vector<Vector2> out;
    for (int y = 0; y < (int)map.rows.size(); y++) {
        for (int x = 0; x < (int)map.rows[y].size(); x++) {
            if (map.rows[y][x] == c) {
                out.push_back({ (x + 0.5f) * map.tile, (y + 0.5f) * map.tile });
            }
        }
    }
    return out;
}

void DrawTileMap(const TileMap& map, Color solid) {
    for (int y = 0; y < (int)map.rows.size(); y++) {
        for (int x = 0; x < (int)map.rows[y].size(); x++) {
            if (map.rows[y][x] != '#') continue;
            Rectangle r = { x * map.tile, y * map.tile, map.tile, map.tile };
            DrawRectangleRec(r, solid);
            DrawRectangleLinesEx(r, 1, Fade(BLACK, 0.25f));   // нүднүүдийн зааг
        }
    }
}
