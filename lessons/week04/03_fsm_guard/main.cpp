// Долоо хоног 4 · 3: State machine (FSM) — харуул хэрхэн «шийддэг» вэ
//
// Дайсан нэг мөчид нэг л ТӨЛӨВТ (state) байна. Төлөв бүр 2 зүйлтэй:
//   1) Энэ төлөвт юу хийх вэ          (PATROL: цэгүүдээр алхах …)
//   2) Хэзээ өөр төлөв рүү шилжих вэ  (тоглогчийг харвал → CHASE …)
//
//   PATROL ──харсан──► CHASE ──ойрхон──► ATTACK
//     ▲                  │  ▲              │
//     │             алдсан  └───холдсон────┘
//     │                  ▼
//   RETURN ◄──3 сек── SEARCH (сүүлд харсан газар руу очиж эргэн тойрноо харна)
//
// Харах = зай < VIEW_DIST  БА  өнцөг < VIEW_ANGLE  БА  дунд нь хана байхгүй.
// RETURN: харуул явсан замаа «талхны үйрмэг» (breadcrumbs) болгон санаж, буцахдаа дагана.
//
// WASD / сум: хөдлөх (харуулаас хурдан)   F1: үйрмэг харуулах

#include "raylib.h"
#include "raymath.h"
#include <string>
#include <vector>

const int   SCREEN_W = 960, SCREEN_H = 540, PLAY_W = 700;
const float PLAYER_SPEED = 210.0f;
const float WALK_SPEED   = 80.0f;
const float CHASE_SPEED  = 160.0f;
const float VIEW_DIST    = 240.0f;
const float VIEW_ANGLE   = 35.0f;    // градус, нэг тал руу
const float ATTACK_DIST  = 34.0f;
const float BODY_R       = 12.0f;

enum State { PATROL, CHASE, ATTACK, SEARCH, RETURN };
const char* STATE_NAME[]  = { "PATROL", "CHASE", "ATTACK", "SEARCH", "RETURN" };
const Color STATE_COLOR[] = { SKYBLUE, ORANGE, RED, YELLOW, LIME };

struct Guard {
    Vector2 pos;
    float   facing;          // харж буй чиглэл (радиан)
    State   state;
    int     waypoint;        // дараагийн эргүүлийн цэг
    Vector2 lastSeen;        // тоглогчийг сүүлд харсан газар
    float   timer;
    std::vector<Vector2> crumbs;   // эргүүлээс гарснаас хойшхи зам
};

std::vector<Rectangle> walls = {
    { 150, 120, 30, 200 }, { 300, 300, 220, 30 }, { 480, 80, 30, 150 }, { 80, 420, 160, 30 }, { 600, 380, 30, 120 },
};
std::vector<Vector2> patrol = { { 250, 80 }, { 420, 80 }, { 420, 250 }, { 250, 250 } };

bool HitsWall(Vector2 p, float r) {
    if (p.x < r || p.y < r || p.x > PLAY_W - r || p.y > SCREEN_H - r) return true;
    for (const Rectangle& w : walls) if (CheckCollisionCircleRec(p, r, w)) return true;
    return false;
}

// X, Y тус бүрээр хөдөлгөж хананд гулсуулна
void Move(Vector2& p, Vector2 delta) {
    if (!HitsWall({ p.x + delta.x, p.y }, BODY_R)) p.x += delta.x;
    if (!HitsWall({ p.x, p.y + delta.y }, BODY_R)) p.y += delta.y;
}

// target руу алхаж, хүрсэн бол true
bool WalkTo(Guard& g, Vector2 target, float speed, float dt) {
    Vector2 d = Vector2Subtract(target, g.pos);
    float len = Vector2Length(d);
    if (len < 4.0f) return true;
    g.facing = atan2f(d.y, d.x);
    Move(g.pos, Vector2Scale(d, fminf(speed * dt, len) / len));
    return false;
}

bool LineClear(Vector2 a, Vector2 b) {
    for (const Rectangle& w : walls)
        for (float t = 0; t <= 1.0f; t += 0.02f)
            if (CheckCollisionPointRec(Vector2Lerp(a, b, t), w)) return false;
    return true;
}

bool CanSee(const Guard& g, Vector2 target) {
    Vector2 d = Vector2Subtract(target, g.pos);
    if (Vector2Length(d) > VIEW_DIST) return false;
    float diff = atan2f(d.y, d.x) - g.facing;
    while (diff > PI)  diff -= 2 * PI;
    while (diff < -PI) diff += 2 * PI;
    if (fabsf(diff) > VIEW_ANGLE * DEG2RAD) return false;
    return LineClear(g.pos, target);
}

std::string lastChange;   // TextFormat-ийн буфер дахин ашиглагддаг тул хуулж хадгална
void ChangeState(Guard& g, State next, const char* why) {
    if (g.state == PATROL && next != PATROL) g.crumbs.clear();   // эргүүлээс гарлаа: замаа санаж эхэлнэ
    lastChange = TextFormat("%s -> %s (%s)", STATE_NAME[g.state], STATE_NAME[next], why);
    g.state = next;
    g.timer = 0;
}

void UpdateGuard(Guard& g, Vector2 player, int& hits, float dt) {
    g.timer += dt;
    bool sees = CanSee(g, player);
    float dist = Vector2Distance(g.pos, player);
    if (sees) g.lastSeen = player;

    switch (g.state) {
    case PATROL:
        if (WalkTo(g, patrol[g.waypoint], WALK_SPEED, dt)) g.waypoint = (g.waypoint + 1) % (int)patrol.size();
        if (sees) ChangeState(g, CHASE, "sees you");
        break;
    case CHASE:
        WalkTo(g, player, CHASE_SPEED, dt);
        if (dist < ATTACK_DIST)  ChangeState(g, ATTACK, "close");
        else if (!sees)          ChangeState(g, SEARCH, "lost sight");
        break;
    case ATTACK:
        g.facing = atan2f(player.y - g.pos.y, player.x - g.pos.x);
        if (g.timer > 0.6f) { hits++; g.timer = 0; }
        if (dist > ATTACK_DIST + 16) ChangeState(g, CHASE, "you ran");
        break;
    case SEARCH:
        if (WalkTo(g, g.lastSeen, WALK_SPEED * 1.5f, dt) || g.timer > 1.5f) g.facing += 2.5f * dt;  // эргэн тойрноо харах
        if (sees)              ChangeState(g, CHASE, "found you");
        else if (g.timer > 4)  ChangeState(g, RETURN, "gave up");
        break;
    case RETURN:
        if (g.crumbs.empty()) { ChangeState(g, PATROL, "home"); break; }
        if (WalkTo(g, g.crumbs.back(), WALK_SPEED, dt)) g.crumbs.pop_back();
        if (sees) ChangeState(g, CHASE, "sees you");
        break;
    }

    // Явсан замаа санах (RETURN үед биш)
    if (g.state == CHASE || g.state == SEARCH || g.state == ATTACK)
        if (g.crumbs.empty() || Vector2Distance(g.crumbs.back(), g.pos) > 16) g.crumbs.push_back(g.pos);
}

void DrawRules(State cur) {
    struct Rule { State s; const char* text; };
    Rule rules[] = {
        { PATROL, "walk waypoints" },     { PATROL, "see you -> CHASE" },
        { CHASE,  "run to you" },         { CHASE,  "close -> ATTACK" },   { CHASE, "lost sight -> SEARCH" },
        { ATTACK, "hit every 0.6 s" },    { ATTACK, "you ran -> CHASE" },
        { SEARCH, "go to last seen, look" }, { SEARCH, "see you -> CHASE" }, { SEARCH, "4 s -> RETURN" },
        { RETURN, "follow crumbs back" }, { RETURN, "see you -> CHASE" },  { RETURN, "home -> PATROL" },
    };
    int x = PLAY_W + 16, y = 16;
    DrawText("STATE MACHINE", x, y, 20, RAYWHITE);
    y += 34;
    State prev = (State)-1;
    for (const Rule& r : rules) {
        bool on = r.s == cur;
        if (r.s != prev) {
            y += 6;
            DrawRectangle(x - 6, y - 2, 236, 22, on ? STATE_COLOR[r.s] : Color{ 45, 48, 60, 255 });
            DrawText(STATE_NAME[r.s], x, y, 18, on ? BLACK : GRAY);
            y += 24;
            prev = r.s;
        }
        DrawText(r.text, x + 12, y, 15, on ? RAYWHITE : Color{ 110, 110, 120, 255 });
        y += 19;
    }
}

int main() {
    InitWindow(SCREEN_W, SCREEN_H, "Week 4 - State machine guard");
    SetTargetFPS(60);

    Guard g = { patrol[0], 0, PATROL, 1, patrol[0], 0, {} };
    Vector2 player = { 620, 120 };
    int hits = 0;
    bool showCrumbs = false;

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        if (dt > 0.05f) dt = 0.05f;

        Vector2 in = { 0, 0 };
        if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) in.x += 1;
        if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT))  in.x -= 1;
        if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN))  in.y += 1;
        if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP))    in.y -= 1;
        if (IsKeyPressed(KEY_F1)) showCrumbs = !showCrumbs;
        Move(player, Vector2Scale(Vector2Normalize(in), PLAYER_SPEED * dt));

        UpdateGuard(g, player, hits, dt);

        BeginDrawing();
        ClearBackground(Color{ 28, 30, 38, 255 });

        // Харах конус
        Color cone = Fade(STATE_COLOR[g.state], 0.18f);
        DrawCircleSector(g.pos, VIEW_DIST, (g.facing * RAD2DEG) - VIEW_ANGLE, (g.facing * RAD2DEG) + VIEW_ANGLE, 24, cone);

        for (const Rectangle& w : walls) DrawRectangleRec(w, Color{ 120, 124, 140, 255 });
        for (size_t i = 0; i < patrol.size(); i++) {
            DrawCircleV(patrol[i], 5, Fade(SKYBLUE, 0.5f));
            DrawLineV(patrol[i], patrol[(i + 1) % patrol.size()], Fade(SKYBLUE, 0.15f));
        }
        if (showCrumbs) for (Vector2 c : g.crumbs) DrawCircleV(c, 3, Fade(LIME, 0.7f));
        if (g.state == SEARCH || g.state == CHASE) DrawCircleLinesV(g.lastSeen, 8, YELLOW);

        bool hurt = g.state == ATTACK && g.timer < 0.15f && hits > 0;
        DrawCircleV(player, BODY_R, hurt ? RED : Color{ 90, 200, 255, 255 });
        DrawCircleV(g.pos, BODY_R, STATE_COLOR[g.state]);
        DrawLineEx(g.pos, Vector2Add(g.pos, { cosf(g.facing) * 20, sinf(g.facing) * 20 }), 3, BLACK);
        DrawText(STATE_NAME[g.state], (int)g.pos.x - 24, (int)g.pos.y - 32, 16, STATE_COLOR[g.state]);

        DrawRectangle(PLAY_W, 0, SCREEN_W - PLAY_W, SCREEN_H, Color{ 18, 19, 25, 255 });
        DrawRules(g.state);
        DrawText(TextFormat("hits taken: %d", hits), PLAY_W + 16, SCREEN_H - 70, 18, RAYWHITE);
        DrawText(lastChange.c_str(), PLAY_W + 16, SCREEN_H - 44, 14, GRAY);
        DrawText("WASD move  F1 crumbs", 10, SCREEN_H - 24, 16, GRAY);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
