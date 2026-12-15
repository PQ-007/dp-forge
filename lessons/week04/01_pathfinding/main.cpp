// Долоо хоног 4 · 1: Зам хайх (pathfinding) — BFS, Dijkstra, A*
//
// Grid = граф: нүд бүр = зангилаа (node), зэргэлдээ хоёр нүд = ирмэг (edge).
// Гурван алгоритм бүгд НЭГ загвартай:
//   1) Эхлэлийг «шалгах жагсаалт»-д (frontier) хийнэ
//   2) Жагсаалтаас нэг нүд авч, хөршүүдийг нь жагсаалтад нэмнэ
//      (хөрш бүрт «хаанаас ирсэн бэ» гэдгийг санана: from[])
//   3) Зорилгод хүрвэл from[]-оор буцаж алхаад замаа олно
// Ялгаа нь ганцхан: ЖАГСААЛТААС АЛЬ НҮДИЙГ ЭХЭЛЖ АВАХ ВЭ.
//   BFS      — хамгийн эрт орсныг (дараалал, queue). Алхмын тоогоор хамгийн богино.
//   Dijkstra — замын зардал нь хамгийн бага байгааг. Шавар (зардал 5) тойрно.
//   A*       — зардал + «зорилго хүртэл хэр хол вэ» гэсэн таамаг (heuristic).
//              Зорилго руу чиглэж хайдаг тул цөөн нүд шалгана.
//
// Хулгана зүүн: хана   баруун: шавар   S / G: эхлэл / зорилгыг хулганы нүдэнд тавих
// 1 BFS  2 Dijkstra  3 A*   SPACE: дахин хайх   TAB: хурд   F1: зардлын тоо   C: цэвэрлэх

#include "raylib.h"
#include <cmath>
#include <queue>
#include <vector>

const int COLS = 32, ROWS = 17, CELL = 30, TOP = 30;
const int SCREEN_W = COLS * CELL;          // 960
const int SCREEN_H = TOP + ROWS * CELL;    // 540
const float INF = 1e9f;

enum Tile { EMPTY, WALL, MUD };
enum Algo { BFS, DIJKSTRA, ASTAR };
const char* ALGO_NAME[]  = { "BFS", "Dijkstra", "A*" };
const Color ALGO_COLOR[] = { SKYBLUE, VIOLET, ORANGE };

int Id(int c, int r) { return r * COLS + c; }
int Col(int id)      { return id % COLS; }
int Row(int id)      { return id / COLS; }

float StepCost(Tile t) { return t == MUD ? 5.0f : 1.0f; }

// Таамаг: хана, шаврыг үл тоогоод хэдэн алхам үлдсэн бэ (Manhattan зай)
float Heuristic(int a, int b) { return (float)(std::abs(Col(a) - Col(b)) + std::abs(Row(a) - Row(b))); }

struct Item { float pri; int id; };
struct Smaller { bool operator()(const Item& a, const Item& b) const { return a.pri > b.pri; } };

struct Search {
    Algo algo = BFS;
    std::vector<float> g;        // эхлэлээс энэ нүд хүртэлх зардал (BFS-д: алхмын тоо)
    std::vector<int>   from;     // аль нүднээс ирсэн бэ
    std::vector<bool>  closed;   // шалгаж дууссан нүд
    std::priority_queue<Item, std::vector<Item>, Smaller> open;   // frontier: pri бага нь эхэлж гарна
    int  counter = 0;            // BFS-д: хэд дэх нь орсон бэ
    int  visited = 0;
    bool done = false, found = false;
    std::vector<int> path;
};

void StartSearch(Search& s, Algo algo, int start) {
    s = Search{};
    s.algo = algo;
    s.g.assign(COLS * ROWS, INF);
    s.from.assign(COLS * ROWS, -1);
    s.closed.assign(COLS * ROWS, false);
    s.g[start] = 0;
    s.open.push({ 0, start });
    s.counter = 1;
}

// Алгоритмын НЭГ алхам: жагсаалтаас нэг нүд авч, хөршүүдийг нэмнэ
void StepSearch(Search& s, const std::vector<Tile>& grid, int goal) {
    if (s.done) return;
    if (s.open.empty()) { s.done = true; return; }     // зам байхгүй

    int cur = s.open.top().id;
    s.open.pop();
    if (s.closed[cur]) return;                         // хуучин, үнэтэй хувилбар нь: алгас
    s.closed[cur] = true;
    s.visited++;

    if (cur == goal) {                                 // олдлоо! from[]-оор буцаж алхна
        s.done = s.found = true;
        for (int n = goal; n != -1; n = s.from[n]) s.path.push_back(n);
        return;
    }

    const int dc[4] = { 1, -1, 0, 0 };
    const int dr[4] = { 0, 0, 1, -1 };
    for (int k = 0; k < 4; k++) {
        int c = Col(cur) + dc[k], r = Row(cur) + dr[k];
        if (c < 0 || c >= COLS || r < 0 || r >= ROWS) continue;
        int nb = Id(c, r);
        if (grid[nb] == WALL || s.closed[nb]) continue;

        if (s.algo == BFS) {
            if (s.g[nb] < INF) continue;               // аль хэдийн жагсаалтад байгаа
            s.g[nb]    = s.g[cur] + 1;
            s.from[nb] = cur;
            s.open.push({ (float)s.counter++, nb });   // эрт орсон нь эрт гарна = queue
        } else {
            float ng = s.g[cur] + StepCost(grid[nb]);
            if (ng >= s.g[nb]) continue;               // өмнө нь илүү хямд зам олдсон
            s.g[nb]    = ng;
            s.from[nb] = cur;
            float h = (s.algo == ASTAR) ? Heuristic(nb, goal) * 1.001f : 0.0f;
            s.open.push({ ng + h, nb });
        }
    }
}

float PathCost(const Search& s, const std::vector<Tile>& grid) {
    float cost = 0;
    for (size_t i = 0; i + 1 < s.path.size(); i++) cost += StepCost(grid[s.path[i]]);
    return cost;
}

Vector2 Center(int id) { return { Col(id) * CELL + CELL / 2.0f, TOP + Row(id) * CELL + CELL / 2.0f }; }

int main() {
    InitWindow(SCREEN_W, SCREEN_H, "Week 4 - Pathfinding: BFS, Dijkstra, A*");
    SetTargetFPS(60);

    std::vector<Tile> grid(COLS * ROWS, EMPTY);
    // Анхны газрын зураг: «U» хэлбэрийн хана + шаварт зурвас
    for (int r = 3; r <= 13; r++) grid[Id(20, r)] = WALL;
    for (int c = 12; c <= 20; c++) grid[Id(c, 3)] = WALL, grid[Id(c, 13)] = WALL;
    for (int r = 0; r <= 9; r++) grid[Id(9, r)] = WALL;
    for (int r = 9; r < ROWS; r++) for (int c = 24; c <= 26; c++) grid[Id(c, r)] = MUD;

    int start = Id(3, 8), goal = Id(29, 8);
    Algo algo = BFS;
    const int SPEEDS[] = { 1, 3, 10, 100000 };
    const char* SPEED_NAME[] = { "slow", "normal", "fast", "instant" };
    int speed = 1;
    bool showCost = false;
    Tile paint = WALL;

    Search s;
    StartSearch(s, algo, start);

    while (!WindowShouldClose()) {
        // ---- INPUT ----
        bool restart = false;
        if (IsKeyPressed(KEY_ONE))   { algo = BFS;      restart = true; }
        if (IsKeyPressed(KEY_TWO))   { algo = DIJKSTRA; restart = true; }
        if (IsKeyPressed(KEY_THREE)) { algo = ASTAR;    restart = true; }
        if (IsKeyPressed(KEY_SPACE)) restart = true;
        if (IsKeyPressed(KEY_TAB))   speed = (speed + 1) % 4;
        if (IsKeyPressed(KEY_F1))    showCost = !showCost;
        if (IsKeyPressed(KEY_C))     { grid.assign(COLS * ROWS, EMPTY); restart = true; }

        Vector2 m = GetMousePosition();
        int mc = (int)m.x / CELL, mr = ((int)m.y - TOP) / CELL;
        bool inGrid = m.y >= TOP && mc >= 0 && mc < COLS && mr >= 0 && mr < ROWS;
        if (inGrid) {
            int id = Id(mc, mr);
            // Дарсан мөчид: тухайн нүд аль хэдийн тийм бол арилгах горим
            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))  paint = (grid[id] == WALL) ? EMPTY : WALL;
            if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) paint = (grid[id] == MUD)  ? EMPTY : MUD;
            bool drag = IsMouseButtonDown(MOUSE_BUTTON_LEFT) || IsMouseButtonDown(MOUSE_BUTTON_RIGHT);
            if (drag && id != start && id != goal && grid[id] != paint) { grid[id] = paint; restart = true; }
            if (IsKeyPressed(KEY_S) && grid[id] != WALL && id != goal)  { start = id; restart = true; }
            if (IsKeyPressed(KEY_G) && grid[id] != WALL && id != start) { goal = id;  restart = true; }
        }
        if (restart) StartSearch(s, algo, start);

        // ---- UPDATE: нэг frame-д хэдэн алхам хийх вэ ----
        for (int i = 0; i < SPEEDS[speed] && !s.done; i++) StepSearch(s, grid, goal);

        // ---- DRAW ----
        BeginDrawing();
        ClearBackground(Color{ 24, 26, 34, 255 });
        Color ac = ALGO_COLOR[algo];

        for (int id = 0; id < COLS * ROWS; id++) {
            int x = Col(id) * CELL, y = TOP + Row(id) * CELL;
            if (grid[id] == WALL)     DrawRectangle(x, y, CELL, CELL, Color{ 120, 124, 140, 255 });
            else if (grid[id] == MUD) DrawRectangle(x, y, CELL, CELL, Color{ 110, 78, 50, 255 });
            if (s.closed[id])                     DrawRectangle(x, y, CELL, CELL, Fade(ac, 0.40f));
            else if (s.g[id] < INF)               DrawRectangle(x + 3, y + 3, CELL - 6, CELL - 6, Fade(ac, 0.75f));
            DrawRectangleLines(x, y, CELL, CELL, Color{ 40, 43, 55, 255 });
            if (showCost && s.g[id] < INF) DrawText(TextFormat("%d", (int)s.g[id]), x + 3, y + 3, 10, RAYWHITE);
        }

        for (size_t i = 0; i + 1 < s.path.size(); i++) DrawLineEx(Center(s.path[i]), Center(s.path[i + 1]), 5, YELLOW);
        DrawCircleV(Center(start), CELL * 0.38f, LIME);
        DrawCircleV(Center(goal),  CELL * 0.38f, RED);

        DrawRectangle(0, 0, SCREEN_W, TOP, Color{ 14, 15, 20, 255 });
        DrawText(ALGO_NAME[algo], 10, 6, 20, ac);
        const char* status = !s.done ? "searching..." : s.found ? "found" : "NO PATH";
        DrawText(TextFormat("visited %d  path %d steps, cost %.0f  %s",
                            s.visited, s.found ? (int)s.path.size() - 1 : 0, s.found ? PathCost(s, grid) : 0.0f, status),
                 120, 8, 18, RAYWHITE);
        const char* help = TextFormat("1/2/3  SPACE  TAB:%s  S/G  L:wall R:mud", SPEED_NAME[speed]);
        DrawText(help, SCREEN_W - MeasureText(help, 14) - 10, 10, 14, GRAY);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
