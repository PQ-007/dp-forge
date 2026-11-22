#pragma once
// Зураг: бүх texture-ийг нэг удаа ачаалж, нэг газар хадгална.
#include "raylib.h"
#include <vector>

// Sprite sheet: олон frame хажуу хажуудаа нэг зурагт. feetY = frame доторх хөлний өндөр.
struct Sheet {
    Texture2D tex;
    int       frames;
    float     feetY;
};

// Бүх зураг. LoadArt() дуудсаны дараа хаанаас ч art.castle гэх мэтээр хэрэглэнэ.
struct Art {
    Texture2D tileset;     // газар, хад (9 × 6 нүд)
    Texture2D shadow;
    Sheet foam, waterRock, tree, castle, enemyRun;
};
extern Art art;            // art.cpp дотор нэг л ширхэг бий

void LoadArt();            // InitWindow-ийн ДАРАА дуудна
void UnloadArt();
int  AnimFrame(float fps = 10.0f);                     // одоогийн анимэйшны frame
void DrawSheet(const Sheet& s, int frame, Vector2 feet, bool flip = false, Color tint = WHITE);

// Y-sort хийж зурах зүйл (мод, цайз, дайсан …)
struct Sprite {
    Vector2      feet;
    const Sheet* sheet;
    int          frame;
    bool         flip;
    Color        tint;
};
void DrawSprites(std::vector<Sprite> list);            // хөлний y-ээр эрэмбэлээд зурна
