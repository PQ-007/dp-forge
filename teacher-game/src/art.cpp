#include "art.h"
#include <algorithm>

// Зургийн хавтас (teacher-game/assets/). CMake бүтэн замыг өгнө — game/-ийн ASSETS_DIR-тэй адил.
#ifndef ASSETS_DIR
#define ASSETS_DIR "teacher-game/assets/"
#endif

Art art;

static Sheet LoadSheet(const char* path, int frames, float feetY) {
    return { LoadTexture(path), frames, feetY };
}

void LoadArt() {
    art.tileset   = LoadTexture(ASSETS_DIR "Terrain/Tileset/Tilemap_color1.png");
    art.shadow    = LoadTexture(ASSETS_DIR "Terrain/Tileset/Shadow.png");
    art.foam      = LoadSheet(ASSETS_DIR "Terrain/Tileset/Water Foam.png", 16, 128);
    art.waterRock = LoadSheet(ASSETS_DIR "Terrain/Decorations/Rocks in the Water/Water Rocks_01.png", 16, 48);
    art.tree      = LoadSheet(ASSETS_DIR "Terrain/Resources/Wood/Trees/Tree1.png", 8, 241);
    art.castle    = LoadSheet(ASSETS_DIR "Buildings/Blue Buildings/Castle.png", 1, 249);
    art.enemyRun  = LoadSheet(ASSETS_DIR "Units/Red Units/Warrior/Warrior_Run.png", 6, 137);
}

void UnloadArt() {
    UnloadTexture(art.tileset);
    UnloadTexture(art.shadow);
    for (Sheet* s : { &art.foam, &art.waterRock, &art.tree, &art.castle, &art.enemyRun })
        UnloadTexture(s->tex);
}

int AnimFrame(float fps) {
    return (int)(GetTime() * fps);
}

void DrawSheet(const Sheet& s, int frame, Vector2 feet, bool flip, Color tint) {
    float fw = (float)s.tex.width / s.frames;
    Rectangle src = { (frame % s.frames) * fw, 0, flip ? -fw : fw, (float)s.tex.height };
    DrawTextureRec(s.tex, src, { feet.x - fw / 2, feet.y - s.feetY }, tint);
}

void DrawSprites(std::vector<Sprite> list) {
    std::sort(list.begin(), list.end(),
              [](const Sprite& a, const Sprite& b) { return a.feet.y < b.feet.y; });
    for (const Sprite& sp : list)
        DrawSheet(*sp.sheet, sp.frame, sp.feet, sp.flip, sp.tint);
}
