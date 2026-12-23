// Долоо хоног 5 · 1: Пакет ба router — мессеж сүлжээгээр хэрхэн явдаг вэ
//
// Мессеж бүтнээрээ явдаггүй. Жижиг ПАКЕТ болгон хувааж, тус бүрд нь дугаар (seq) өгнө.
// Router бүтэн замыг мэддэггүй. Зөвхөн хүснэгтээсээ (routing table) хардаг:
//     «SERVER рүү явах бол ДАРААГИЙН хөрш хэн бэ?»  → тэр хөрш рүү дамжуулна.
//
// Хүснэгтийг Dijkstra-аар бодно (4-р долоо хоног!). F1 дарж сумнуудыг хар: яг flow field шиг.
//
// Туршаад үз:
//   1) SPACE дараад пакетууд явж байхад router дээр дарж унтраа. Юу алдагдав? Хэдэн секундийн дараа юу болов?
//   2) M: олон замаар явуул. Пакетууд дарааллаараа ирж байна уу?
//
// SPACE: илгээх   Хулгана: router унтраах / асаах   M: нэг зам / олон зам   F1: хүснэгтийн сум   R: бүгдийг асаах

#include "raylib.h"
#include "raymath.h"
#include <string>
#include <vector>

const int   SCREEN_W = 960, SCREEN_H = 540, PLAY_W = 700;
const float PACKET_SPEED  = 170.0f;   // пиксел / секунд
const float SEND_GAP      = 0.3f;     // хоёр пакетын хоорондох хугацаа
const float REROUTE_DELAY = 1.5f;     // router унасныг бусад нь мэдэх хүртэлх хугацаа
const int   CHUNK         = 2;        // нэг пакетад хэдэн үсэг
const float NODE_R        = 22.0f;
const float FAR_AWAY      = 1e9f;
const std::string MESSAGE = "HELLO FROM MONGOLIA!";

struct Node { const char* name; Vector2 pos; bool up; };
struct Link { int a, b; float slow; };   // slow: 1 = шилэн кабель, 3 = 3 дахин удаан холбоос
struct Packet { int seq; int from, to; float traveled; };

const int YOU = 0, SERVER = 9;
std::vector<Node> nodes = {
    { "YOU", { 50, 240 }, true },  { "A", { 180, 120 }, true }, { "B", { 180, 360 }, true },
    { "C", { 310, 235 }, true },   { "D", { 340, 80 }, true },  { "E", { 330, 390 }, true },
    { "F", { 480, 150 }, true },   { "G", { 470, 320 }, true }, { "H", { 570, 235 }, true },
    { "SERVER", { 650, 120 }, true },
};
const std::vector<Link> links = {
    { 0, 1, 1 }, { 0, 2, 1 }, { 1, 3, 1 }, { 2, 3, 3 }, { 1, 4, 1 }, { 2, 5, 1 }, { 3, 6, 3 }, { 3, 7, 1 },
    { 4, 6, 1 }, { 5, 7, 1 }, { 6, 8, 1 }, { 7, 8, 1 }, { 6, 9, 1 }, { 8, 9, 1 },
};

std::vector<int>   nextHop;    // ROUTING TABLE: nextHop[i] = i-ээс SERVER рүү явах дараагийн хөрш (-1 = зам байхгүй)
std::vector<float> dist;       // SERVER хүртэлх зай
std::vector<std::string> logLines;

void Log(const char* text) {
    logLines.push_back(text);
    if (logLines.size() > 9) logLines.erase(logLines.begin());
}

// Холбоосын «зардал» = туулах хугацаа: урт × удаашрал
float LinkCost(int a, int b) {
    for (const Link& l : links)
        if ((l.a == a && l.b == b) || (l.a == b && l.b == a))
            return Vector2Distance(nodes[a].pos, nodes[b].pos) * l.slow;
    return FAR_AWAY;
}

std::vector<int> Neighbors(int n) {
    std::vector<int> out;
    for (const Link& l : links) {
        if (l.a == n) out.push_back(l.b);
        if (l.b == n) out.push_back(l.a);
    }
    return out;
}

// Dijkstra, SERVER-ээс эхэлж. Асаалттай router-уудаар л явна.
void BuildRoutingTables() {
    int count = (int)nodes.size();
    nextHop.assign(count, -1);
    dist.assign(count, FAR_AWAY);
    std::vector<bool> done(count, false);
    dist[SERVER] = 0;
    while (true) {
        int cur = -1;
        for (int i = 0; i < count; i++)
            if (!done[i] && dist[i] < FAR_AWAY && (cur == -1 || dist[i] < dist[cur])) cur = i;
        if (cur == -1) break;
        done[cur] = true;
        for (int n : Neighbors(cur)) {
            float d = dist[cur] + LinkCost(cur, n);
            if (nodes[n].up && d < dist[n]) { dist[n] = d; nextHop[n] = cur; }
        }
    }
}

// Router-ийн цорын ганц ажил: энэ пакетыг дараа нь хэнд өгөх вэ?
int ChooseNext(int node, bool manyPaths) {
    if (!manyPaths) return nextHop[node];
    // Олон зам: SERVER рүү ойртуулдаг хөршүүдээс санамсаргүй нэгийг сонгоно
    std::vector<int> closer;
    for (int n : Neighbors(node)) if (dist[n] < dist[node]) closer.push_back(n);
    if (closer.empty()) return -1;
    return closer[GetRandomValue(0, (int)closer.size() - 1)];
}

void DrawArrow(Vector2 a, Vector2 b, Color c) {
    Vector2 dir = Vector2Normalize(Vector2Subtract(b, a));
    Vector2 side = { -dir.y, dir.x };
    Vector2 tip = Vector2Add(a, Vector2Scale(dir, NODE_R + 26));
    Vector2 base = Vector2Add(a, Vector2Scale(dir, NODE_R + 12));
    DrawLineEx(Vector2Add(a, Vector2Scale(dir, NODE_R)), base, 4, c);
    DrawLineEx(tip, Vector2Add(base, Vector2Scale(side, 8)), 4, c);
    DrawLineEx(tip, Vector2Subtract(base, Vector2Scale(side, 8)), 4, c);
}

int main() {
    InitWindow(SCREEN_W, SCREEN_H, "Week 5 - Packets and routers");
    SetTargetFPS(60);

    const int total = ((int)MESSAGE.size() + CHUNK - 1) / CHUNK;
    std::vector<Packet> packets;          // яг одоо утсан дотор яваа пакетууд
    std::vector<bool> got(total, false);  // SERVER хүлээж авсан дугаарууд
    std::string order;                    // ямар дарааллаар ирсэн
    int   nextToSend = total, arrived = 0, lost = 0;
    float sendTimer = 0, rerouteTimer = 0;
    bool  manyPaths = false, showTable = false;
    BuildRoutingTables();

    while (!WindowShouldClose()) {
        float dt = fminf(GetFrameTime(), 0.05f);

        // ---- INPUT ----
        if (IsKeyPressed(KEY_SPACE)) {
            packets.clear();
            got.assign(total, false);
            order.clear();
            logLines.clear();
            nextToSend = arrived = lost = 0;
            sendTimer = 0;
        }
        if (IsKeyPressed(KEY_M))  manyPaths = !manyPaths;
        if (IsKeyPressed(KEY_F1)) showTable = !showTable;
        if (IsKeyPressed(KEY_R)) {
            for (Node& n : nodes) n.up = true;
            rerouteTimer = REROUTE_DELAY;
        }
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            for (int i = 0; i < (int)nodes.size(); i++)
                if (i != YOU && i != SERVER && CheckCollisionPointCircle(GetMousePosition(), nodes[i].pos, NODE_R)) {
                    nodes[i].up = !nodes[i].up;
                    rerouteTimer = REROUTE_DELAY;     // бусад router шууд мэдэхгүй!
                    Log(TextFormat("router %s is %s", nodes[i].name, nodes[i].up ? "ON" : "DOWN"));
                }

        // ---- UPDATE ----
        if (rerouteTimer > 0) {
            rerouteTimer -= dt;
            if (rerouteTimer <= 0) { BuildRoutingTables(); Log("new routes ready"); }
        }

        // Илгээгч: пакетуудыг нэг нэгээр нь гаргана
        sendTimer -= dt;
        if (nextToSend < total && sendTimer <= 0) {
            int to = ChooseNext(YOU, manyPaths);
            if (to == -1) { lost++; Log(TextFormat("#%d lost: no route", nextToSend)); }
            else packets.push_back({ nextToSend, YOU, to, 0 });
            nextToSend++;
            sendTimer = SEND_GAP;
        }

        // Пакет бүр утсаараа явж, дараагийн router дээр ирнэ
        for (size_t i = 0; i < packets.size();) {
            Packet& p = packets[i];
            p.traveled += PACKET_SPEED * dt;
            bool remove = false;
            if (p.traveled >= LinkCost(p.from, p.to)) {
                int here = p.to;
                if (!nodes[here].up) {
                    lost++; remove = true;
                    Log(TextFormat("#%d lost: router %s is down", p.seq, nodes[here].name));
                } else if (here == SERVER) {
                    got[p.seq] = true; arrived++; remove = true;
                    order += TextFormat("%d ", p.seq);
                } else {
                    int to = ChooseNext(here, manyPaths);
                    if (to == -1) { lost++; remove = true; Log(TextFormat("#%d lost: no route", p.seq)); }
                    else { p.from = here; p.to = to; p.traveled = 0; }
                }
            }
            if (remove) packets.erase(packets.begin() + i);
            else i++;
        }

        // ---- DRAW ----
        BeginDrawing();
        ClearBackground(Color{ 28, 30, 38, 255 });

        for (const Link& l : links) {
            bool ok = nodes[l.a].up && nodes[l.b].up;
            DrawLineEx(nodes[l.a].pos, nodes[l.b].pos, l.slow > 1 ? 1.0f : 4.0f, ok ? Color{ 80, 86, 104, 255 } : Color{ 48, 50, 60, 255 });
        }
        for (int i = 0; i < (int)nodes.size(); i++) {
            const Node& n = nodes[i];
            bool end = i == YOU || i == SERVER;
            if (showTable && n.up && nextHop[i] != -1) DrawArrow(n.pos, nodes[nextHop[i]].pos, YELLOW);
            DrawCircleV(n.pos, NODE_R, !n.up ? Color{ 90, 35, 40, 255 } : end ? Color{ 60, 130, 90, 255 } : Color{ 62, 90, 140, 255 });
            if (!n.up) DrawText("X", (int)n.pos.x - 6, (int)n.pos.y - 10, 20, RED);
            else if (!end) DrawText(n.name, (int)n.pos.x - 6, (int)n.pos.y - 10, 20, RAYWHITE);
            if (end) DrawText(n.name, (int)n.pos.x - MeasureText(n.name, 16) / 2, (int)n.pos.y - 42, 16, LIME);
        }
        for (const Packet& p : packets) {
            float t = p.traveled / LinkCost(p.from, p.to);
            Vector2 pos = Vector2Lerp(nodes[p.from].pos, nodes[p.to].pos, fminf(t, 1.0f));
            DrawRectangleRounded({ pos.x - 13, pos.y - 10, 26, 20 }, 0.4f, 4, ORANGE);
            const char* s = TextFormat("%d", p.seq);
            DrawText(s, (int)pos.x - MeasureText(s, 16) / 2, (int)pos.y - 8, 16, BLACK);
        }

        // SERVER талд мессежийг дугаараар нь угсарна
        DrawText("server puts it together by number:", 20, 436, 16, GRAY);
        DrawText("thin line = slow link", 520, 436, 16, GRAY);
        for (int i = 0; i < total; i++) {
            Rectangle r = { 20.0f + i * 66, 460, 60, 36 };
            DrawRectangleRec(r, got[i] ? Color{ 60, 130, 90, 255 } : Color{ 45, 48, 60, 255 });
            if (got[i]) DrawText(MESSAGE.substr(i * CHUNK, CHUNK).c_str(), (int)r.x + 18, (int)r.y + 8, 22, RAYWHITE);
            DrawText(TextFormat("%d", i), (int)r.x + 3, (int)r.y + 2, 10, GRAY);
        }
        DrawText("SPACE send  click router: on/off  M paths  F1 tables  R repair", 20, SCREEN_H - 26, 16, GRAY);

        int x = PLAY_W + 16;
        DrawRectangle(PLAY_W, 0, SCREEN_W - PLAY_W, SCREEN_H, Color{ 18, 19, 25, 255 });
        DrawText("PACKETS", x, 16, 20, RAYWHITE);
        DrawText(TextFormat("sent %d / %d", nextToSend, total), x, 48, 18, RAYWHITE);
        DrawText(TextFormat("arrived %d", arrived), x, 72, 18, LIME);
        DrawText(TextFormat("lost %d", lost), x + 120, 72, 18, lost ? RED : GRAY);
        DrawText(manyPaths ? "mode: MANY paths" : "mode: ONE best path", x, 104, 18, SKYBLUE);
        DrawText("arrival order:", x, 140, 16, GRAY);
        DrawText(order.c_str(), x, 162, 18, YELLOW);
        DrawText("what happened:", x, 206, 16, GRAY);
        for (size_t i = 0; i < logLines.size(); i++)
            DrawText(logLines[i].c_str(), x, 230 + (int)i * 22, 15, RAYWHITE);
        if (rerouteTimer > 0) DrawText("routers are finding\na new way...", x, 450, 18, ORANGE);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
