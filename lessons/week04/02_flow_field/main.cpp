// Долоо хоног 4 · 2: Flow field — 500 дайсанд нэг л удаа зам хайх
//
// 500 дайсан тус бүр A* хийвэл = секундэд 60 × 500 хайлт. Хэтэрхий их.
// Оронд нь ЗОРИЛГООС эхлэн НЭГ BFS хийнэ: нүд бүрт «зорилго хүртэл хэдэн алхам» гэж бичнэ
// (distance field). Дараа нь нүд бүр хамгийн бага тоотой хөрш рүүгээ заасан сумтай болно.
// Дайсан бүр зөвхөн зогсож буй нүднийхээ сумыг дагана. RTS, zombie тоглоомууд ингэдэг.
//
// Мөн «steering»: дайсан бүр бие биенээсээ бага зэрэг түлхэгдэнэ (separation),
// тиймээс нэг цэг дээр бөөгнөрөхгүй, урсгал шиг хөдөлнө.
//
// Хулгана зүүн: зорилго тавих   баруун (чирэх): хана   F1: тоо / сум   +/-: дайсны тоо

#include "raylib.h"
#include "raymath.h"
#include <deque>
#include <vector>

const int COLS = 48, ROWS = 27, CELL = 20;
const int SCREEN_W = COLS * CELL, SCREEN_H = ROWS * CELL;   // 960 x 540
const float SPEED = 110.0f;
const float RADIUS = 4.0f;

int Id(int c, int r) { return r * COLS + c; }

struct Agent { Vector2 pos, vel; };

bool IsWallAt(const std::vector<bool>& wall, Vector2 p) {
    int c = (int)(p.x / CELL), r = (int)(p.y / CELL);
    if (c < 0 || c >= COLS || r < 0 || r >= ROWS) return true;
    return wall[Id(c, r)];
}

// Зорилгоос эхэлсэн BFS: dist[нүд] = зорилго хүртэлх алхам (-1 = хүрэх боломжгүй)
void BuildField(const std::vector<bool>& wall, int goal, std::vector<int>& dist, std::vector<Vector2>& dir) {
    dist.assign(COLS * ROWS, -1);
    dir.assign(COLS * ROWS, Vector2{ 0, 0 });
    std::deque<int> q;
    dist[goal] = 0;
    q.push_back(goal);
    const int dc[4] = { 1, -1, 0, 0 }, dr[4] = { 0, 0, 1, -1 };
    while (!q.empty()) {
        int cur = q.front(); q.pop_front();
        for (int k = 0; k < 4; k++) {
            int c = cur % COLS + dc[k], r = cur / COLS + dr[k];
            if (c < 0 || c >= COLS || r < 0 || r >= ROWS) continue;
            int nb = Id(c, r);
            if (wall[nb] || dist[nb] != -1) continue;
            dist[nb] = dist[cur] + 1;
            q.push_back(nb);
        }
    }
    // Нүд бүрийн сум: 8 хөршөөс хамгийн бага dist-тэй рүү (буланг хайчлахгүй)
    for (int id = 0; id < COLS * ROWS; id++) {
        if (dist[id] <= 0) continue;
        int c = id % COLS, r = id / COLS, best = dist[id];
        Vector2 d = { 0, 0 };
        for (int dy = -1; dy <= 1; dy++)
            for (int dx = -1; dx <= 1; dx++) {
                int nc = c + dx, nr = r + dy;
                if ((dx == 0 && dy == 0) || nc < 0 || nc >= COLS || nr < 0 || nr >= ROWS) continue;
                if (dx != 0 && dy != 0 && (wall[Id(nc, r)] || wall[Id(c, nr)])) continue;
                int nd = dist[Id(nc, nr)];
                if (nd >= 0 && nd < best) { best = nd; d = { (float)dx, (float)dy }; }
            }
        dir[id] = Vector2Normalize(d);
    }
}

Vector2 RandomOpenPos(const std::vector<bool>& wall) {
    for (;;) {
        Vector2 p = { (float)GetRandomValue(CELL, SCREEN_W - CELL), (float)GetRandomValue(CELL, SCREEN_H - CELL) };
        if (!IsWallAt(wall, p)) return p;
    }
}

int main() {
    InitWindow(SCREEN_W, SCREEN_H, "Week 4 - Flow field: one search, many enemies");
    SetTargetFPS(60);

    std::vector<bool> wall(COLS * ROWS, false);
    for (int r = 4; r < 20; r++) wall[Id(16, r)] = true;
    for (int r = 8; r < ROWS; r++) wall[Id(31, r)] = true;
    for (int c = 20; c < 28; c++) wall[Id(c, 14)] = true;

    int goal = Id(42, 4);
    std::vector<int> dist;
    std::vector<Vector2> dir;
    double t0 = GetTime();
    BuildField(wall, goal, dist, dir);
    double fieldMs = (GetTime() - t0) * 1000.0;   // хэдэн миллисекунд зарцуулсан бэ

    std::vector<Agent> agents;
    for (int i = 0; i < 300; i++) agents.push_back({ RandomOpenPos(wall), { 0, 0 } });

    int view = 0;          // 0: юу ч үгүй, 1: сум, 2: зай (тоо)
    bool paintWall = true;

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        if (dt > 0.05f) dt = 0.05f;

        // ---- INPUT ----
        bool rebuild = false;
        Vector2 m = GetMousePosition();
        int mc = (int)m.x / CELL, mr = (int)m.y / CELL;
        bool inGrid = mc >= 0 && mc < COLS && mr >= 0 && mr < ROWS;
        if (inGrid) {
            int id = Id(mc, mr);
            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && !wall[id]) { goal = id; rebuild = true; }
            if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) paintWall = !wall[id];
            if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT) && id != goal && wall[id] != paintWall) { wall[id] = paintWall; rebuild = true; }
        }
        if (IsKeyPressed(KEY_F1)) view = (view + 1) % 3;
        if (IsKeyPressed(KEY_EQUAL) || IsKeyPressed(KEY_KP_ADD))
            for (int i = 0; i < 100; i++) agents.push_back({ RandomOpenPos(wall), { 0, 0 } });
        if ((IsKeyPressed(KEY_MINUS) || IsKeyPressed(KEY_KP_SUBTRACT)) && agents.size() >= 100)
            agents.resize(agents.size() - 100);

        if (rebuild) {
            double t0 = GetTime();
            BuildField(wall, goal, dist, dir);
            fieldMs = (GetTime() - t0) * 1000.0;
        }

        // ---- UPDATE ----
        for (size_t i = 0; i < agents.size(); i++) {
            Agent& a = agents[i];
            int c = (int)(a.pos.x / CELL), r = (int)(a.pos.y / CELL);
            Vector2 flow = (c >= 0 && c < COLS && r >= 0 && r < ROWS) ? dir[Id(c, r)] : Vector2{ 0, 0 };
            Vector2 want = Vector2Scale(flow, SPEED);

            // Separation: хэт ойр хөршөөсөө түлхэгдэх
            Vector2 push = { 0, 0 };
            for (size_t j = 0; j < agents.size(); j++) {
                if (i == j) continue;
                Vector2 d = Vector2Subtract(a.pos, agents[j].pos);
                float l2 = Vector2LengthSqr(d);
                if (l2 > 0.01f && l2 < 100.0f) push = Vector2Add(push, Vector2Scale(d, 1.0f / l2));
            }
            want = Vector2Add(want, Vector2Scale(push, 600.0f));

            // Steering: хурдаа хүссэн хурд руугаа аажмаар эргүүлэх
            a.vel = Vector2Add(a.vel, Vector2Scale(Vector2Subtract(want, a.vel), 6.0f * dt));

            // X, Y тус бүрээр хөдөлгөөд хананд орвол буцаана (3-р долоо хоног)
            Vector2 nx = { a.pos.x + a.vel.x * dt, a.pos.y };
            if (!IsWallAt(wall, nx)) a.pos = nx; else a.vel.x = 0;
            Vector2 ny = { a.pos.x, a.pos.y + a.vel.y * dt };
            if (!IsWallAt(wall, ny)) a.pos = ny; else a.vel.y = 0;
        }

        // ---- DRAW ----
        BeginDrawing();
        ClearBackground(Color{ 22, 24, 30, 255 });
        int maxD = 1;
        for (int d : dist) if (d > maxD) maxD = d;
        for (int id = 0; id < COLS * ROWS; id++) {
            int x = (id % COLS) * CELL, y = (id / COLS) * CELL;
            if (wall[id]) { DrawRectangle(x, y, CELL, CELL, Color{ 120, 124, 140, 255 }); continue; }
            if (view > 0 && dist[id] >= 0) {
                float t = (float)dist[id] / maxD;
                DrawRectangle(x, y, CELL, CELL, ColorLerp(Color{ 60, 140, 90, 255 }, Color{ 40, 30, 70, 255 }, t));
            }
            if (view == 1 && dist[id] > 0) {
                Vector2 cpos = { x + CELL / 2.0f, y + CELL / 2.0f };
                Vector2 tip = Vector2Add(cpos, Vector2Scale(dir[id], CELL * 0.4f));
                DrawLineV(cpos, tip, Fade(WHITE, 0.6f));
                DrawCircleV(tip, 1.5f, Fade(WHITE, 0.8f));
            }
            if (view == 2 && dist[id] >= 0) DrawText(TextFormat("%d", dist[id]), x + 2, y + 5, 10, Fade(WHITE, 0.7f));
        }
        DrawCircle((goal % COLS) * CELL + CELL / 2, (goal / COLS) * CELL + CELL / 2, CELL * 0.6f, RED);
        for (const Agent& a : agents) DrawCircleV(a.pos, RADIUS, Color{ 255, 200, 90, 255 });

        DrawRectangle(0, 0, 520, 50, Fade(BLACK, 0.6f));
        DrawText(TextFormat("enemies: %d   path searches per frame: 1 (A* each: %d)", (int)agents.size(), (int)agents.size()),
                 8, 6, 16, RAYWHITE);
        DrawText(TextFormat("field build: %.3f ms   L: goal  R: walls  F1: view  +/-: enemies", fieldMs), 8, 28, 14, GRAY);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
