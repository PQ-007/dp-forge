// Долоо хоног 4 · 5: Neural network — цэгүүдийг ялгаж сурах
//
// Нейрон = оролтуудыг жинтэйгээр нэмээд (w1·x + w2·y + b), «шахах» функцээр (tanh) дамжуулна.
// Сүлжээ = нейронуудын давхаргууд. МЭДЛЭГ НЬ ЗӨВХӨН ЖИНГҮҮД (тоонууд) — баруун талын шугамууд.
// Сургах = буруу хариулт болгоны дараа жин бүрийг алдаа багасах зүг рүү бага зэрэг түлхэх
// (gradient descent, backpropagation). Секундэд мянга мянган удаа.
//
// Туршаад үз:
//   N: «1 нейрон» ↔ «2 давхарга». 1 нейрон зөвхөн ШУУД шугамаар хуваана: 3 (тойрог), 4 (XOR) дээр чадахгүй.
//   Өнгөт талбар = сүлжээ цэг бүрийг аль анги гэж бодож байна.
//
// 1 2 бөөгнөрөл  2 тойрог  3 XOR  4 спираль   Хулгана: зүүн = цэнхэр, баруун = улбар цэг нэмэх
// N: сүлжээ солих   R: жинг санамсаргүй болгох   SPACE: сургалтыг зогсоох   C: цэгүүдийг арилгах

#include "raylib.h"
#include <cmath>
#include <random>
#include <vector>

const int SCREEN_W = 960, SCREEN_H = 540;
const int FIELD = 540;               // зүүн талын талбай (540 × 540)
const int PIXEL = 10;                // өнгөт талбарын нэг нүд
const float LEARN_RATE = 0.03f;
const int STEPS_PER_FRAME = 400;

std::mt19937 rng(std::random_device{}());
float RandN(float s) { return std::normal_distribution<float>(0.0f, s)(rng); }
float RandU(float a, float b) { return std::uniform_real_distribution<float>(a, b)(rng); }

struct Point { float x, y; int label; };   // x, y ∈ [-1, 1], label 0 / 1

// ---------------- Сүлжээ ----------------
struct Net {
    std::vector<int> size;                                   // давхарга бүрийн нейроны тоо
    std::vector<std::vector<std::vector<float>>> w;          // w[l][j][i]: l давхаргын j нейроны i оролтын жин
    std::vector<std::vector<float>> b;                       // b[l][j]
    std::vector<std::vector<float>> a;                       // a[l][j]: идэвх (forward-ийн үр дүн)
};

Net MakeNet(std::vector<int> size) {
    Net n;
    n.size = size;
    n.a.resize(size.size());
    for (size_t l = 0; l < size.size(); l++) n.a[l].assign(size[l], 0);
    for (size_t l = 1; l < size.size(); l++) {
        float s = std::sqrt(1.0f / size[l - 1]);
        n.w.push_back(std::vector<std::vector<float>>(size[l], std::vector<float>(size[l - 1])));
        n.b.push_back(std::vector<float>(size[l], 0.0f));
        for (auto& row : n.w.back()) for (float& x : row) x = RandN(s);
    }
    return n;
}

float Sigmoid(float x) { return 1.0f / (1.0f + std::exp(-x)); }

// Урагш: оролт → давхарга бүр → гаралт (0..1: «цэнхэр байх магадлал»)
float Forward(Net& n, float x, float y) {
    n.a[0][0] = x; n.a[0][1] = y;
    size_t L = n.size.size();
    for (size_t l = 1; l < L; l++)
        for (int j = 0; j < n.size[l]; j++) {
            float sum = n.b[l - 1][j];
            for (int i = 0; i < n.size[l - 1]; i++) sum += n.w[l - 1][j][i] * n.a[l - 1][i];
            n.a[l][j] = (l == L - 1) ? Sigmoid(sum) : std::tanh(sum);
        }
    return n.a[L - 1][0];
}

// Нэг жишээгээр сургах: алдааг гаралтаас эхлэн буцааж тараана (backpropagation)
void Train(Net& n, const Point& p) {
    float out = Forward(n, p.x, p.y);
    size_t L = n.size.size();
    std::vector<float> delta = { out - (float)p.label };     // гаралтын алдаа
    for (size_t l = L - 1; l >= 1; l--) {
        std::vector<float> prev(n.size[l - 1], 0.0f);
        for (int j = 0; j < n.size[l]; j++) {
            for (int i = 0; i < n.size[l - 1]; i++) {
                prev[i] += n.w[l - 1][j][i] * delta[j];
                n.w[l - 1][j][i] -= LEARN_RATE * delta[j] * n.a[l - 1][i];   // жинг алдаа багасах зүг рүү
            }
            n.b[l - 1][j] -= LEARN_RATE * delta[j];
        }
        if (l == 1) break;
        for (int i = 0; i < n.size[l - 1]; i++) prev[i] *= 1.0f - n.a[l - 1][i] * n.a[l - 1][i];  // tanh-ийн уламжлал
        delta = prev;
    }
}

// ---------------- Өгөгдөл ----------------
std::vector<Point> MakeData(int kind) {
    std::vector<Point> pts;
    for (int i = 0; i < 200; i++) {
        float x = RandU(-1, 1), y = RandU(-1, 1);
        int label = 0;
        if (kind == 1) {                                       // 2 бөөгнөрөл
            label = i % 2;
            float cx = label ? -0.45f : 0.45f, cy = label ? -0.35f : 0.35f;
            x = cx + RandN(0.2f); y = cy + RandN(0.2f);
        } else if (kind == 2) {                                // тойрог
            label = (x * x + y * y < 0.4f) ? 1 : 0;
        } else if (kind == 3) {                                // XOR
            label = ((x > 0) != (y > 0)) ? 1 : 0;
        } else {                                               // спираль
            label = i % 2;
            float t = RandU(0.0f, 1.0f), ang = t * 3.5f * PI + label * PI;
            x = t * 0.9f * std::cos(ang) + RandN(0.03f);
            y = t * 0.9f * std::sin(ang) + RandN(0.03f);
        }
        pts.push_back({ x, y, label });
    }
    return pts;
}

Vector2 ToScreen(float x, float y) { return { (x + 1) * 0.5f * FIELD, (1 - (y + 1) * 0.5f) * FIELD }; }

const Color BLUE_C   = { 70, 140, 255, 255 };
const Color ORANGE_C = { 255, 150, 50, 255 };

void DrawNet(const Net& n, int x0, int y0, int w, int h) {
    size_t L = n.size.size();
    auto nodePos = [&](size_t l, int j) {
        float x = x0 + (L == 1 ? 0 : (float)l / (L - 1) * w);
        float y = y0 + (j + 0.5f) * h / n.size[l];
        return Vector2{ x, y };
    };
    for (size_t l = 1; l < L; l++)
        for (int j = 0; j < n.size[l]; j++)
            for (int i = 0; i < n.size[l - 1]; i++) {
                float wt = n.w[l - 1][j][i];
                float th = std::fmin(std::fabs(wt) * 1.5f, 5.0f) + 0.3f;
                DrawLineEx(nodePos(l - 1, i), nodePos(l, j), th, Fade(wt > 0 ? BLUE_C : ORANGE_C, 0.7f));
            }
    for (size_t l = 0; l < L; l++)
        for (int j = 0; j < n.size[l]; j++) {
            float act = n.a[l][j];
            DrawCircleV(nodePos(l, j), 8, Color{ 30, 32, 40, 255 });
            DrawCircleLinesV(nodePos(l, j), 8, act >= 0 ? BLUE_C : ORANGE_C);
        }
}

int main() {
    InitWindow(SCREEN_W, SCREEN_H, "Week 4 - Neural network learns to separate dots");
    SetTargetFPS(60);

    int dataset = 2;
    std::vector<Point> pts = MakeData(dataset);
    bool deep = true;
    auto build = [&]() { return deep ? MakeNet({ 2, 8, 8, 1 }) : MakeNet({ 2, 1 }); };
    Net net = build();
    bool training = true;
    long long steps = 0;

    while (!WindowShouldClose()) {
        // ---- INPUT ----
        for (int k = 1; k <= 4; k++)
            if (IsKeyPressed(KEY_ZERO + k)) { dataset = k; pts = MakeData(k); net = build(); steps = 0; }
        if (IsKeyPressed(KEY_N))     { deep = !deep; net = build(); steps = 0; }
        if (IsKeyPressed(KEY_R))     { net = build(); steps = 0; }
        if (IsKeyPressed(KEY_C))     pts.clear();
        if (IsKeyPressed(KEY_SPACE)) training = !training;
        Vector2 m = GetMousePosition();
        if (m.x < FIELD) {
            float x = m.x / FIELD * 2 - 1, y = 1 - m.y / FIELD * 2;
            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))  pts.push_back({ x, y, 1 });
            if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) pts.push_back({ x, y, 0 });
        }

        // ---- UPDATE: санамсаргүй цэгүүдээр олон удаа сургана ----
        if (training && !pts.empty()) {
            std::uniform_int_distribution<int> pick(0, (int)pts.size() - 1);
            for (int i = 0; i < STEPS_PER_FRAME; i++) Train(net, pts[pick(rng)]);
            steps += STEPS_PER_FRAME;
        }
        int correct = 0;
        for (const Point& p : pts) if ((Forward(net, p.x, p.y) > 0.5f) == (p.label == 1)) correct++;

        // ---- DRAW ----
        BeginDrawing();
        ClearBackground(Color{ 18, 19, 25, 255 });
        for (int py = 0; py < FIELD; py += PIXEL)
            for (int px = 0; px < FIELD; px += PIXEL) {
                float x = (px + PIXEL / 2.0f) / FIELD * 2 - 1, y = 1 - (py + PIXEL / 2.0f) / FIELD * 2;
                float o = Forward(net, x, y);
                Color c = ColorLerp(ORANGE_C, BLUE_C, o);
                float conf = std::fabs(o - 0.5f) * 2;          // итгэлтэй байх тусам тод
                DrawRectangle(px, py, PIXEL, PIXEL, Fade(c, 0.15f + 0.45f * conf));
            }
        for (const Point& p : pts) {
            Vector2 s = ToScreen(p.x, p.y);
            DrawCircleV(s, 5, p.label ? BLUE_C : ORANGE_C);
            DrawCircleLinesV(s, 5, WHITE);
        }

        int px0 = FIELD + 30;
        DrawText(deep ? "2 hidden layers (8 + 8 neurons)" : "1 neuron (straight line only)", px0, 14, 20, RAYWHITE);
        int weights = 0;
        for (auto& layer : net.w) for (auto& row : layer) weights += (int)row.size() + 1;
        DrawText(TextFormat("numbers to learn: %d   training steps: %lld", weights, steps), px0, 42, 14, GRAY);
        DrawNet(net, px0 + 20, 80, SCREEN_W - px0 - 60, 300);
        DrawText("input x,y", px0, 390, 14, GRAY);
        DrawText("output", SCREEN_W - 80, 390, 14, GRAY);
        DrawText(TextFormat("accuracy: %d / %d", correct, (int)pts.size()), px0, 420, 22, correct == (int)pts.size() ? LIME : RAYWHITE);
        DrawText(training ? "training..." : "PAUSED", px0 + 260, 424, 18, training ? LIME : YELLOW);
        DrawText("1 blobs  2 circle  3 XOR  4 spiral", px0, 465, 16, GRAY);
        DrawText("N network  R reset  SPACE pause  C clear", px0, 487, 16, GRAY);
        DrawText("mouse L/R: add blue/orange dot", px0, 509, 16, GRAY);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
