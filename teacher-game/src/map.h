#pragma once
// Арлын map: текстээр бичсэн түвшин + Tiny Swords зургаар зурах.
//
//   '.' ус     'g' газар    'H' өндөрлөг    'T' мод     'w' усан дахь чулуу
//   'E' дайсан гарах эрэг    'C' цайз    '1'…'9' дайсны замын цэгүүд (дарааллаар)
#include "raylib.h"
#include <string>
#include <vector>

struct Map {
    std::vector<std::string> rows;
};

Map  LoadLevel1();                                   // W4: текст файлаас уншдаг болно

char At(const Map& m, int r, int c);                 // map-ийн гадна = ус
bool IsLand(const Map& m, int r, int c);
bool IsHigh(const Map& m, int r, int c);
bool IsCliff(const Map& m, int r, int c);            // өндөрлөгийн доорх хадан хана

Vector2 TileCenter(int r, int c);
Vector2 TileFeet(int r, int c);                      // нүдний доод хэсэг (sprite-ийн хөл)
Vector2 FindTile(const Map& m, char ch);             // 'E', 'C' хаана байна
std::vector<Vector2> PathWaypoints(const Map& m);    // E → 1 → 2 … → C  (W6: BFS орлоно)
std::vector<Vector2> TreeSpots(const Map& m);

void DrawMapGround(const Map& m);                    // ус, хөөс, газар, хад (давхаргаар)
void DrawMapDebug(const Map& m, const std::vector<Vector2>& path);
