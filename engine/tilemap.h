#pragma once
// engine/tilemap — түвшинг текстээр зурах (Долоо хоног 3)
//
//   '#' = хатуу блок     '.' = хоосон     бусад тэмдэгт = таны хүссэн утга ('P', 'C' …)
//
// Ашиглах:
//   TileMap map = { { "..........",
//                     "..C...###.",
//                     "##########" }, 40.0f };
//   std::vector<Rectangle> solids = SolidRects(map);      // мөргөлдөөнд
//   std::vector<Vector2>   coins  = TileCenters(map, 'C'); // 'C' бүрийн төв
//   DrawTileMap(map, DARKGRAY);                           // DRAW хэсэгт

#include "raylib.h"
#include <string>
#include <vector>

struct TileMap {
    std::vector<std::string> rows;   // мөр бүр = нэг эгнээ нүд
    float tile;                      // нэг нүдний хэмжээ (пиксел)
};

std::vector<Rectangle> SolidRects(const TileMap& map);           // '#' бүрийн тэгш өнцөгт
std::vector<Vector2>   TileCenters(const TileMap& map, char c);  // c тэмдэгт бүхий нүднүүдийн төв
void                   DrawTileMap(const TileMap& map, Color solid);
