// Долоо хоног 5 · 3: UDP ба TCP — пакет алдагдвал яах вэ
//
// Интернет (IP) юу ч амладаггүй: пакет алдагдаж, дараалал солигдож болно. Дээр нь хоёр арга бий:
//
//   UDP: илгээгээд март. Хурдан, гэхдээ цоорхой үлдэнэ.          → тоглоом, видео дуудлага
//   TCP: дугаарла, ACK хүлээ, ирээгүйг ДАХИН илгээ. Бүрэн, удаан. → вэб, файл, чат
//
// TCP-ийн дүрэм (хялбаршуулсан):
//   1) Гар барих:  SYN →   ← SYN-ACK   ACK →       (эхлээд холбогдоно)
//   2) WINDOW: ACK хүлээлгүй зэрэг явуулж болох пакетын тоо
//   3) ACK n = «n-ээс өмнөх бүгд ирсэн, одоо n-ийг хүлээж байна»
//   4) TIMEOUT хугацаанд ACK ирээгүй бол хамгийн эртнийхийг дахин илгээнэ
//
// Туршаад үз: алдагдал 0% → 20% → 50% (UP/DOWN). Дараа нь window 1 → 8 (LEFT/RIGHT).
//
// SPACE: дахин эхлэх   UP/DOWN: алдагдал   LEFT/RIGHT: TCP window

#include "raylib.h"
#include <string>
#include <vector>

const int   SCREEN_W = 960, SCREEN_H = 540;
const float ONE_WAY  = 1.0f;     // нэг тийш явах хугацаа (бодит байдалд ~0.05 с, энд удаашруулсан)
const float SEND_GAP = 0.15f;    // дараалсан хоёр пакетын зай
const float TIMEOUT  = 2.6f;     // 2 × ONE_WAY-ээс их байх ёстой: ACK буцаж ирэх хугацаа
const float LEFT_X = 90, RIGHT_X = 870;
const std::string MESSAGE = "HELLO INTERNET!!";
const int N = (int)MESSAGE.size();   // үсэг бүр = 1 пакет

enum Kind { DATA, ACK, SYN, SYN_ACK, HELLO_ACK };   // HELLO_ACK = гар барилтын 3 дахь алхам
struct Packet {
    Kind  kind;
    int   seq;
    float t;          // 0 = илгээсэн, 1 = хүрсэн
    bool  lost;
    float lostAt;     // замын аль хэсэгт алга болох
    bool  again;      // дахин илгээсэн үү
};

int lossPercent = 20;
int window = 4;

Packet MakePacket(Kind kind, int seq, bool again = false) {
    bool lost = GetRandomValue(1, 100) <= lossPercent;
    return { kind, seq, 0, lost, GetRandomValue(25, 75) / 100.0f, again };
}

// Пакетуудыг хөдөлгөөд, хүрсэнийг нь arrived-д буцаана
std::vector<Packet> MovePackets(std::vector<Packet>& wire, float dt) {
    std::vector<Packet> arrived;
    for (size_t i = 0; i < wire.size();) {
        Packet& p = wire[i];
        p.t += dt / ONE_WAY;
        bool gone = p.lost && p.t > p.lostAt + 0.3f;      // 0.3: улаан X-ийг харуулах хугацаа
        if (!p.lost && p.t >= 1) { arrived.push_back(p); gone = true; }
        if (gone) wire.erase(wire.begin() + i);
        else i++;
    }
    return arrived;
}

// ---------------- UDP ----------------
struct Udp {
    std::vector<Packet> wire;
    std::vector<bool> got = std::vector<bool>(N, false);
    int   next = 0;
    float gap = 0, time = 0;
    bool  done = false;

    void Update(float dt) {
        if (done) return;
        time += dt;
        gap -= dt;
        if (next < N && gap <= 0) { wire.push_back(MakePacket(DATA, next++)); gap = SEND_GAP; }
        for (const Packet& p : MovePackets(wire, dt)) got[p.seq] = true;
        done = next == N && wire.empty();
    }
};

// ---------------- TCP ----------------
struct Tcp {
    std::vector<Packet> wire;
    // Илгээгч
    bool  connected = false;
    float synTimer = 0;                                    // 0 болоход SYN илгээнэ
    int   base = 0;                                        // ACK ирээгүй хамгийн эртний пакет
    int   next = 0;                                        // дараагийн шинэ пакет
    std::vector<float> sentAt = std::vector<float>(N, 0.0f);
    int   sent = 0, resent = 0;
    // Хүлээн авагч
    std::vector<bool> got = std::vector<bool>(N, false);
    int   expected = 0;                                    // дараалан бүрэн ирсэн хэсгийн төгсгөл
    float gap = 0, time = 0, doneTime = 0;

    void SendData(int seq, bool again) {
        wire.push_back(MakePacket(DATA, seq, again));
        sentAt[seq] = time;
        sent++;
        if (again) resent++;
        gap = SEND_GAP;
    }

    void Update(float dt) {
        if (base == N) return;                             // бүгд батлагдсан
        time += dt;
        gap -= dt;

        for (const Packet& p : MovePackets(wire, dt)) {
            switch (p.kind) {
            case SYN:     wire.push_back(MakePacket(SYN_ACK, 0)); break;
            case SYN_ACK: if (!connected) { connected = true; wire.push_back(MakePacket(HELLO_ACK, 0)); gap = SEND_GAP; } break;
            case DATA:
                got[p.seq] = true;
                while (expected < N && got[expected]) expected++;
                if (expected == N && doneTime == 0) doneTime = time;
                wire.push_back(MakePacket(ACK, expected));
                break;
            case HELLO_ACK: break;                          // холбогдлоо. (DATA ирсэн ч сервер үүнийг мэднэ)
            case ACK:     if (p.seq > base) base = p.seq; break;
            }
        }

        if (!connected) {
            synTimer -= dt;
            if (synTimer <= 0) { wire.push_back(MakePacket(SYN, 0)); synTimer = TIMEOUT; }
            return;
        }
        if (gap > 0 || base == N) return;
        if (base < next && time - sentAt[base] > TIMEOUT) SendData(base, true);     // ACK ирсэнгүй → дахин
        else if (next < N && next < base + window)        SendData(next++, false);  // window-д зай байна → шинийг
    }
};

bool GoesRight(Kind k) { return k == DATA || k == SYN || k == HELLO_ACK; }

void DrawWire(const std::vector<Packet>& wire, float y) {
    DrawLineEx({ LEFT_X, y }, { RIGHT_X, y }, 2, Color{ 60, 64, 80, 255 });
    DrawLineEx({ LEFT_X, y + 44 }, { RIGHT_X, y + 44 }, 2, Color{ 45, 48, 60, 255 });
    for (const Packet& p : wire) {
        bool right = GoesRight(p.kind);
        float t = p.lost && p.t > p.lostAt ? p.lostAt : p.t;
        float x = right ? LEFT_X + (RIGHT_X - LEFT_X) * t : RIGHT_X - (RIGHT_X - LEFT_X) * t;
        float py = right ? y : y + 44;
        if (p.lost && p.t > p.lostAt) { DrawText("X", (int)x - 8, (int)py - 13, 28, RED); continue; }
        const char* s = p.kind == DATA ? TextFormat("%c", MESSAGE[p.seq]) : p.kind == ACK ? TextFormat("ACK %d", p.seq)
                      : p.kind == SYN ? "SYN" : p.kind == SYN_ACK ? "SYN-ACK" : "ACK";
        float w = (float)MeasureText(s, 16) + 14;
        Color c = p.kind == DATA ? (p.again ? YELLOW : ORANGE) : p.kind == ACK ? SKYBLUE : LIME;
        DrawRectangleRounded({ x - w / 2, py - 12, w, 24 }, 0.4f, 4, c);
        DrawText(s, (int)(x - w / 2) + 7, (int)py - 8, 16, BLACK);
    }
}

// inOrder хүртэлх нь програмд хүрсэн (ногоон). Цаашхи нь ирсэн ч өмнөхөө хүлээж байна (бараан шар).
void DrawSlots(const std::vector<bool>& got, int inOrder, bool finished, int y) {
    for (int i = 0; i < N; i++) {
        Rectangle r = { 90.0f + i * 34, (float)y, 30, 32 };
        Color c = got[i] ? (i < inOrder ? Color{ 50, 140, 80, 255 } : Color{ 120, 105, 40, 255 }) : Color{ 45, 48, 60, 255 };
        DrawRectangleRec(r, c);
        if (got[i]) DrawText(TextFormat("%c", MESSAGE[i]), (int)r.x + 9, (int)r.y + 6, 20, RAYWHITE);
        else if (finished) DrawText("?", (int)r.x + 9, (int)r.y + 6, 20, RED);
    }
}

int main() {
    InitWindow(SCREEN_W, SCREEN_H, "Week 5 - UDP vs TCP");
    SetTargetFPS(60);
    Udp udp;
    Tcp tcp;

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        if (dt > 0.05f) dt = 0.05f;

        // ---- INPUT ----
        bool restart = IsKeyPressed(KEY_SPACE);
        if (IsKeyPressed(KEY_UP)    && lossPercent < 60) { lossPercent += 10; restart = true; }
        if (IsKeyPressed(KEY_DOWN)  && lossPercent > 0)  { lossPercent -= 10; restart = true; }
        if (IsKeyPressed(KEY_RIGHT) && window < 8)       { window++; restart = true; }
        if (IsKeyPressed(KEY_LEFT)  && window > 1)       { window--; restart = true; }
        if (restart) { udp = Udp(); tcp = Tcp(); }

        // ---- UPDATE ----
        udp.Update(dt);
        tcp.Update(dt);

        // ---- DRAW ----
        BeginDrawing();
        ClearBackground(Color{ 24, 26, 34, 255 });
        DrawText(TextFormat("packet loss: %d%%", lossPercent), 20, 12, 22, lossPercent ? ORANGE : LIME);
        DrawText(TextFormat("TCP window: %d", window), 260, 12, 22, SKYBLUE);
        DrawText("SPACE restart  UP/DOWN loss  LEFT/RIGHT window", 500, 16, 16, GRAY);

        int gotCount = 0;
        for (bool g : udp.got) if (g) gotCount++;
        DrawText("UDP", 20, 52, 26, RAYWHITE);
        DrawText("send and forget", 90, 58, 18, GRAY);
        DrawWire(udp.wire, 110);
        DrawText("sender", 20, 122, 16, GRAY);
        DrawText("receiver", 885, 122, 16, GRAY);
        DrawSlots(udp.got, N, udp.done, 186);
        DrawText(TextFormat("%.1f s", udp.time), 660, 184, 20, udp.done ? LIME : RAYWHITE);
        DrawText(TextFormat("got %d / %d", gotCount, N), 750, 184, 20, udp.done && gotCount < N ? RED : RAYWHITE);
        if (udp.done) DrawText(gotCount < N ? "done, with holes" : "done, lucky!", 660, 208, 16, gotCount < N ? RED : LIME);

        DrawLine(0, 250, SCREEN_W, 250, Color{ 60, 64, 80, 255 });

        bool tcpDone = tcp.expected == N;
        DrawText("TCP", 20, 268, 26, RAYWHITE);
        DrawText(!tcp.connected ? "handshake: SYN, SYN-ACK, ACK" : "number, acknowledge, send again", 90, 274, 18, tcp.connected ? GRAY : LIME);
        DrawWire(tcp.wire, 330);
        DrawText("sender", 20, 342, 16, GRAY);
        DrawText("receiver", 885, 342, 16, GRAY);
        DrawSlots(tcp.got, tcp.expected, false, 410);
        DrawText(TextFormat("%.1f s", tcpDone ? tcp.doneTime : tcp.time), 660, 408, 20, tcpDone ? LIME : RAYWHITE);
        DrawText(TextFormat("sent %d (again: %d)", tcp.sent, tcp.resent), 750, 408, 20, RAYWHITE);
        if (tcpDone) DrawText("complete, in order", 660, 432, 16, LIME);

        DrawRectangle(90, 470, 16, 16, Color{ 50, 140, 80, 255 });
        DrawText("given to the program", 114, 470, 16, GRAY);
        DrawRectangle(300, 470, 16, 16, Color{ 120, 105, 40, 255 });
        DrawText("arrived, but waiting for an earlier one", 324, 470, 16, GRAY);
        DrawRectangle(660, 470, 16, 16, YELLOW);
        DrawText("sent again", 684, 470, 16, GRAY);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
