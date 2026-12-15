// Долоо хоног 4 · 4: Генетик алгоритм — дүрэм бичихгүйгээр «сурах»
//
// Хэн ч «хананы хажуугаар тойр» гэж бичээгүй. Оронд нь:
//   1) 300 цэг, тус бүр САНАМСАРГҮЙ «ген»-тэй (алхам бүрт аль зүг рүү түлхэх вэ: 400 сум)
//   2) Бүгдийг тоглуулна. Зорилгод хэр ойр очсоноор оноо (fitness) өгнө
//   3) Сайн оноотой нь эцэг эх болох магадлал өндөр. Хоёр эцэг эхийн генийг холино (crossover)
//   4) Цөөн генийг санамсаргүй өөрчилнө (mutation) → 2-р алхам руу
// Хэдэн арван үеийн дараа цэгүүд хана тойрч зорилгод хүрдэг болно.
// Энэ бол machine learning-ийн нэг хэлбэр: КОМПЬЮТЕР ӨӨРӨӨ сайн тоонуудыг олсон.
//
// TAB: хурд   M: map солих   R: эхнээс нь

#include "raylib.h"
#include "raymath.h"
#include <random>
#include <vector>

const int   SCREEN_W = 960, SCREEN_H = 540;
const int   POP = 300;
const int   LIFE = 400;              // нэг үеийн алхмын тоо
const float STEP_DT = 1.0f / 60.0f;
const float ACCEL = 600.0f;
const float MAX_SPEED = 220.0f;
const float MUTATION = 0.015f;       // ген бүр өөрчлөгдөх магадлал
const Vector2 START = { 480, 500 };
const Vector2 GOAL  = { 480, 50 };

struct Dot {
    std::vector<Vector2> genes;      // алхам бүрийн түлхэх чиглэл
    Vector2 pos, vel;
    bool dead, reached;
    int reachStep;
    float fitness;
};

// 0..1 хооронд санамсаргүй тоо (GetRandomValue нь Windows дээр 32767-оос их тоо өгдөггүй)
std::mt19937 rng(std::random_device{}());
float Rand01() { return std::uniform_real_distribution<float>(0.0f, 1.0f)(rng); }
Vector2 RandomDir() { float a = Rand01() * 2 * PI; return { cosf(a), sinf(a) }; }

std::vector<Rectangle> MakeWalls(int map) {
    if (map == 0) return { { 330, 270, 300, 20 } };
    return { { 0, 330, 620, 20 }, { 340, 180, 620, 20 } };
}

void Reset(Dot& d) { d.pos = START; d.vel = { 0, 0 }; d.dead = d.reached = false; d.reachStep = 0; d.fitness = 0; }

Dot RandomDot() {
    Dot d;
    for (int i = 0; i < LIFE; i++) d.genes.push_back(RandomDir());
    Reset(d);
    return d;
}

void StepDot(Dot& d, int step, const std::vector<Rectangle>& walls) {
    if (d.dead || d.reached) return;
    d.vel = Vector2ClampValue(Vector2Add(d.vel, Vector2Scale(d.genes[step], ACCEL * STEP_DT)), 0, MAX_SPEED);
    d.pos = Vector2Add(d.pos, Vector2Scale(d.vel, STEP_DT));
    if (d.pos.x < 0 || d.pos.y < 0 || d.pos.x > SCREEN_W || d.pos.y > SCREEN_H) d.dead = true;
    for (const Rectangle& w : walls) if (CheckCollisionPointRec(d.pos, w)) d.dead = true;
    if (Vector2Distance(d.pos, GOAL) < 12) { d.reached = true; d.reachStep = step; }
}

// Оноо: хүрсэн бол их (хурдан хүрвэл бүр их), хүрээгүй бол ойр байх тусам их
float Fitness(const Dot& d) {
    if (d.reached) return 2.0f + 8.0f * (1.0f - (float)d.reachStep / LIFE);
    float dist = Vector2Distance(d.pos, GOAL);
    float f = 1.0f / (1.0f + dist * dist / 2000.0f);
    return d.dead ? f * 0.1f : f;      // мөргөлдөж үхвэл оноо 10 дахин бага
}

const Dot& PickParent(const std::vector<Dot>& pop, float total) {
    float r = Rand01() * total;                       // «рулет»: оноо их = магадлал их
    for (const Dot& d : pop) { r -= d.fitness; if (r <= 0) return d; }
    return pop.back();
}

std::vector<Dot> NextGeneration(std::vector<Dot>& pop) {
    float total = 0;
    int best = 0;
    for (int i = 0; i < POP; i++) {
        pop[i].fitness = Fitness(pop[i]);
        total += pop[i].fitness;
        if (pop[i].fitness > pop[best].fitness) best = i;
    }
    std::vector<Dot> next;
    next.push_back(pop[best]);                        // шилдэг нь өөрчлөгдөхгүй үлдэнэ (elitism)
    while ((int)next.size() < POP) {
        const Dot& a = PickParent(pop, total);
        const Dot& b = PickParent(pop, total);
        Dot child = a;
        int cut = GetRandomValue(0, LIFE - 1);         // crossover: эхний хэсэг a-аас, үлдсэн нь b-ээс
        for (int i = cut; i < LIFE; i++) child.genes[i] = b.genes[i];
        for (int i = 0; i < LIFE; i++)                 // mutation
            if (Rand01() < MUTATION) child.genes[i] = RandomDir();
        next.push_back(child);
    }
    for (Dot& d : next) Reset(d);
    return next;
}

int main() {
    InitWindow(SCREEN_W, SCREEN_H, "Week 4 - Genetic algorithm");
    SetTargetFPS(60);

    int map = 0;
    std::vector<Rectangle> walls = MakeWalls(map);
    std::vector<Dot> pop;
    for (int i = 0; i < POP; i++) pop.push_back(RandomDot());
    int step = 0, generation = 1;
    std::vector<int> reachedHistory;
    const int SPEEDS[] = { 1, 4, 20 };
    int speed = 0;

    while (!WindowShouldClose()) {
        bool restart = false;
        if (IsKeyPressed(KEY_TAB)) speed = (speed + 1) % 3;
        if (IsKeyPressed(KEY_M))   { map = 1 - map; walls = MakeWalls(map); restart = true; }
        if (IsKeyPressed(KEY_R))   restart = true;
        if (restart) {
            pop.clear();
            for (int i = 0; i < POP; i++) pop.push_back(RandomDot());
            step = 0; generation = 1; reachedHistory.clear();
        }

        for (int s = 0; s < SPEEDS[speed]; s++) {
            bool anyAlive = false;
            for (Dot& d : pop) { StepDot(d, step, walls); if (!d.dead && !d.reached) anyAlive = true; }
            step++;
            if (step >= LIFE || !anyAlive) {
                int reached = 0;
                for (const Dot& d : pop) if (d.reached) reached++;
                reachedHistory.push_back(reached);
                pop = NextGeneration(pop);
                step = 0;
                generation++;
            }
        }

        BeginDrawing();
        ClearBackground(Color{ 22, 24, 30, 255 });
        for (const Rectangle& w : walls) DrawRectangleRec(w, Color{ 120, 124, 140, 255 });
        DrawCircleV(GOAL, 12, RED);
        DrawCircleV(START, 6, LIME);
        for (int i = POP - 1; i >= 0; i--) {
            const Dot& d = pop[i];
            Color c = d.reached ? LIME : d.dead ? Fade(GRAY, 0.5f) : Fade(SKYBLUE, 0.8f);
            DrawCircleV(d.pos, i == 0 ? 6.0f : 3.0f, i == 0 ? YELLOW : c);   // 0 = өмнөх үеийн шилдэг
        }

        int reachedNow = 0;
        for (const Dot& d : pop) if (d.reached) reachedNow++;
        DrawText(TextFormat("generation %d   step %d/%d   reached %d/%d", generation, step, LIFE, reachedNow, POP), 10, 10, 20, RAYWHITE);
        DrawText(TextFormat("TAB speed x%d   M map   R restart   yellow = last generation's best", SPEEDS[speed]), 10, 36, 14, GRAY);

        // Үе бүрт хэд нь хүрсэн бэ (баруун доод график)
        int gx = SCREEN_W - 250, gy = SCREEN_H - 20, gw = 240, gh = 90;
        DrawRectangle(gx - 4, gy - gh - 22, gw + 8, gh + 30, Fade(BLACK, 0.5f));
        DrawText("reached per generation", gx, gy - gh - 18, 12, GRAY);
        int n = (int)reachedHistory.size(), first = n > 60 ? n - 60 : 0;
        for (int i = first; i < n; i++) {
            int h = reachedHistory[i] * gh / POP;
            DrawRectangle(gx + (i - first) * 4, gy - h, 3, h, LIME);
        }
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
