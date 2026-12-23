// Долоо хоног 5 · 2: Давхаргууд — нэг пакетын дотор яг ямар byte байдаг вэ
//
// Захидлыг дугтуйнд, тэр дугтуйг өөр дугтуйнд хийдэг шиг: давхарга бүр урд нь өөрийн HEADER-ийг наана.
//
//   [Ethernet [IP [TCP [таны текст]]] FCS]
//
//   APP       таны текст               «юу хэлэх вэ»
//   TCP       port, дугаар (seq)       «аль програм, хэд дэх хэсэг»
//   IP        IP хаяг                  «дэлхийн аль компьютер»
//   ETHERNET  MAC хаяг                 «энэ өрөөний аль төхөөрөмж»
//
// Энд харагдаж буй нь жинхэнэ формат: checksum-ууд нь ч зөв бодогдсон.
//
// Туршаад үз:
//   1) Текст бич. Аль byte-ууд өөрчлөгдөж байна вэ? (текстээс гадна!)
//   2) UP / DOWN: дугтуйг нэг нэгээр нь нэм / задал.
//   3) Нэг byte дээр ДАР: 1 бит эвдэрнэ (утсан дахь шуугиан). Аль шалгалт барьж авав?
//
// Үсэг бичих   BACKSPACE: устгах   UP/DOWN: давхарга   Хулгана: byte-ийн утга   Дарах: бит эвдэх   F5: засах

#include "raylib.h"
#include <cstdint>
#include <string>
#include <vector>

const int SCREEN_W = 960, SCREEN_H = 540;
const int COLS = 16, CELL_W = 38, CELL_H = 28, GRID_X = 24, GRID_Y = 216;
const int MAX_TEXT = 40;

typedef std::vector<uint8_t> Bytes;

enum Layer { APP, TCP, IP, ETHERNET };
const char* LAYER_NAME[]  = { "APP", "TCP", "IP", "ETHERNET" };
const Color LAYER_COLOR[] = { { 80, 170, 100, 255 }, { 210, 140, 50, 255 }, { 80, 130, 220, 255 }, { 160, 90, 190, 255 } };

struct Field { int start, len; Layer layer; const char* name; const char* meaning; };

const uint8_t MY_IP[4]      = { 192, 168, 1, 23 };
const uint8_t SERVER_IP[4]  = { 203, 0, 113, 80 };
const uint8_t MY_MAC[6]     = { 0x02, 0x11, 0x22, 0x33, 0x44, 0x55 };
const uint8_t ROUTER_MAC[6] = { 0x02, 0xAA, 0xBB, 0xCC, 0xDD, 0xEE };
const int MY_PORT = 51000, SERVER_PORT = 80;

// Сүлжээнд том тоог «том хэсгээс нь» (big-endian) бичдэг
void Put16(Bytes& b, uint32_t v) { b.push_back((uint8_t)(v >> 8)); b.push_back((uint8_t)v); }
void Put32(Bytes& b, uint32_t v) { Put16(b, v >> 16); Put16(b, v & 0xFFFF); }
void PutAll(Bytes& b, const uint8_t* p, int n) { b.insert(b.end(), p, p + n); }

// Internet checksum: 2 byte-аар нь нэмээд, халисан хэсгийг буцааж нэмээд, битүүдийг урвуулна.
// Checksum нь дотроо байгаа зөв өгөгдөл дээр дахин бодоход 0 гарна.
uint16_t Checksum(const Bytes& b) {
    uint32_t sum = 0;
    for (size_t i = 0; i < b.size(); i += 2)
        sum += (uint32_t)(b[i] << 8) | (i + 1 < b.size() ? b[i + 1] : 0u);
    while (sum >> 16) sum = (sum & 0xFFFF) + (sum >> 16);
    return (uint16_t)~sum;
}

// CRC-32: Ethernet-ийн илүү хүчтэй шалгалт
uint32_t Crc32(const Bytes& b, size_t n) {
    uint32_t crc = 0xFFFFFFFF;
    for (size_t i = 0; i < n; i++) {
        crc ^= b[i];
        for (int k = 0; k < 8; k++) crc = (crc >> 1) ^ ((crc & 1) ? 0xEDB88320u : 0u);
    }
    return ~crc;
}

// TCP-ийн checksum IP хаягуудыг бас хамарна («буруу хүнд ирээгүй биз?»)
Bytes WithPseudoHeader(const Bytes& ipAddresses, const Bytes& segment) {
    Bytes b = ipAddresses;
    Put16(b, 6);                               // 6 = TCP
    Put16(b, (uint32_t)segment.size());
    b.insert(b.end(), segment.begin(), segment.end());
    return b;
}

// ---- Давхарга бүр: header + доторх нь ----
Bytes WrapTcp(const Bytes& data) {
    Bytes b;
    Put16(b, MY_PORT);
    Put16(b, SERVER_PORT);
    Put32(b, 1000);                            // seq
    Put32(b, 5000);                            // ack
    b.push_back(5 << 4);                       // header = 5 × 4 = 20 byte
    b.push_back(0x18);                         // PSH + ACK
    Put16(b, 64240);                           // window
    Put16(b, 0);                               // checksum (дараа нь бөглөнө)
    Put16(b, 0);                               // urgent
    b.insert(b.end(), data.begin(), data.end());

    Bytes ips;
    PutAll(ips, MY_IP, 4);
    PutAll(ips, SERVER_IP, 4);
    uint16_t c = Checksum(WithPseudoHeader(ips, b));
    b[16] = (uint8_t)(c >> 8); b[17] = (uint8_t)c;
    return b;
}

Bytes WrapIp(const Bytes& segment) {
    Bytes b;
    b.push_back(0x45);                         // IPv4, header = 5 × 4 = 20 byte
    b.push_back(0);
    Put16(b, 20 + (uint32_t)segment.size());   // нийт урт
    Put16(b, 0x1234);                          // id
    Put16(b, 0x4000);                          // «бүү хуваа»
    b.push_back(64);                           // TTL
    b.push_back(6);                            // дотор нь TCP
    Put16(b, 0);                               // checksum (дараа нь бөглөнө)
    PutAll(b, MY_IP, 4);
    PutAll(b, SERVER_IP, 4);
    uint16_t c = Checksum(b);                  // зөвхөн IP header
    b[10] = (uint8_t)(c >> 8); b[11] = (uint8_t)c;
    b.insert(b.end(), segment.begin(), segment.end());
    return b;
}

Bytes WrapEthernet(const Bytes& packet) {
    Bytes b;
    PutAll(b, ROUTER_MAC, 6);                  // хүлээн авагч: SERVER биш, гэрийн router!
    PutAll(b, MY_MAC, 6);
    Put16(b, 0x0800);                          // дотор нь IPv4
    b.insert(b.end(), packet.begin(), packet.end());
    while (b.size() < 60) b.push_back(0);      // хамгийн бага хэмжээ хүртэл 0-ээр дүүргэнэ
    uint32_t crc = Crc32(b, b.size());
    for (int i = 0; i < 4; i++) b.push_back((uint8_t)(crc >> (8 * i)));
    return b;
}

// Top давхарга хүртэл боосон byte-ууд, мөн byte бүр ямар талбар болохыг fields-д бичнэ
Bytes Build(const std::string& text, int top, std::vector<Field>& fields) {
    Bytes b(text.begin(), text.end());
    fields.clear();
    auto shift = [&](int n) { for (Field& f : fields) f.start += n; };   // урд нь header нэмэгдэхэд бүгд хойшилно

    fields.push_back({ 0, (int)text.size(), APP, "your text", "ASCII: each letter = 1 byte" });
    if (top >= TCP) {
        b = WrapTcp(b); shift(20);
        fields.insert(fields.end(), {
            { 0, 2, TCP, "source port", "51000 = your browser tab (random)" },
            { 2, 2, TCP, "destination port", "80 = web server program" },
            { 4, 4, TCP, "sequence number", "position of the first byte: puts pieces in order" },
            { 8, 4, TCP, "ack number", "'I have everything before this byte'" },
            { 12, 2, TCP, "header size + flags", "flags: ACK, PSH (others: SYN, FIN, RST)" },
            { 14, 2, TCP, "window", "how many bytes I can receive right now" },
            { 16, 2, TCP, "TCP checksum", "protects your text + TCP header + IP addresses" },
            { 18, 2, TCP, "urgent pointer", "almost never used" } });
    }
    if (top >= IP) {
        b = WrapIp(b); shift(20);
        fields.insert(fields.end(), {
            { 0, 1, IP, "version + header size", "4 = IPv4, 5 = 5 x 4 = 20 bytes" },
            { 1, 1, IP, "type of service", "priority" },
            { 2, 2, IP, "total length", "IP header + TCP header + text" },
            { 4, 2, IP, "id", "used if a packet must be cut" },
            { 6, 2, IP, "fragment flags", "'do not cut this packet'" },
            { 8, 1, IP, "TTL = 64", "each router subtracts 1. At 0 the packet dies" },
            { 9, 1, IP, "protocol", "6 = TCP inside (17 = UDP)" },
            { 10, 2, IP, "IP checksum", "protects only the IP header" },
            { 12, 4, IP, "source IP", "192.168.1.23 = you" },
            { 16, 4, IP, "destination IP", "203.0.113.80 = the server" } });
    }
    if (top >= ETHERNET) {
        int packet = (int)b.size();
        b = WrapEthernet(b); shift(14);
        fields.insert(fields.end(), {
            { 0, 6, ETHERNET, "destination MAC", "your home ROUTER, not the server!" },
            { 6, 6, ETHERNET, "source MAC", "your network card" },
            { 12, 2, ETHERNET, "type", "0800 = IPv4 inside" } });
        int pad = (int)b.size() - 4 - 14 - packet;
        if (pad > 0) fields.push_back({ 14 + packet, pad, ETHERNET, "padding", "zeros: a frame has a minimum size" });
        fields.push_back({ (int)b.size() - 4, 4, ETHERNET, "FCS (CRC-32)", "protects the whole frame" });
    }
    return b;
}

const Field* FieldAt(const std::vector<Field>& fields, int i) {
    for (const Field& f : fields) if (i >= f.start && i < f.start + f.len) return &f;
    return nullptr;
}

void DrawCheck(const char* name, bool used, bool ok, int x, int y) {
    DrawText(name, x, y, 18, used ? RAYWHITE : Color{ 80, 82, 92, 255 });
    if (used) DrawText(ok ? "OK" : "BROKEN!", x + 140, y, 18, ok ? LIME : RED);
    else      DrawText("-", x + 140, y, 18, Color{ 80, 82, 92, 255 });
}

int main() {
    InitWindow(SCREEN_W, SCREEN_H, "Week 5 - Layers: what is inside a packet");
    SetTargetFPS(60);

    std::string text = "hello server";
    int top = ETHERNET;
    std::vector<Field> fields;
    Bytes good = Build(text, top, fields);   // илгээсэн
    Bytes wire = good;                       // утсаар ирсэн (эвдэрсэн байж болно)

    while (!WindowShouldClose()) {
        // ---- INPUT ----
        bool rebuild = IsKeyPressed(KEY_F5);
        for (int c = GetCharPressed(); c > 0; c = GetCharPressed())
            if (c >= 32 && c < 127 && (int)text.size() < MAX_TEXT) { text += (char)c; rebuild = true; }
        if ((IsKeyPressed(KEY_BACKSPACE) || IsKeyPressedRepeat(KEY_BACKSPACE)) && !text.empty()) { text.pop_back(); rebuild = true; }
        if (IsKeyPressed(KEY_UP)   && top < ETHERNET) { top++; rebuild = true; }
        if (IsKeyPressed(KEY_DOWN) && top > APP)      { top--; rebuild = true; }
        if (rebuild) { good = Build(text, top, fields); wire = good; }

        Vector2 m = GetMousePosition();
        int hover = -1;
        for (int i = 0; i < (int)wire.size(); i++) {
            Rectangle r = { (float)GRID_X + i % COLS * CELL_W, (float)GRID_Y + i / COLS * CELL_H, (float)CELL_W, (float)CELL_H };
            if (CheckCollisionPointRec(m, r)) hover = i;
        }
        if (hover != -1 && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) wire[hover] ^= 1;   // 1 бит урвуулах

        // ---- UPDATE: хүлээн авагч ирсэн byte-уудыг шалгана ----
        bool fcsOk = true, ipOk = true, tcpOk = true;
        int ipStart = top >= ETHERNET ? 14 : 0;
        int tcpStart = top >= IP ? ipStart + 20 : 0;
        if (top >= ETHERNET) {
            uint32_t crc = Crc32(wire, wire.size() - 4), sent = 0;
            for (int i = 0; i < 4; i++) sent |= (uint32_t)wire[wire.size() - 4 + i] << (8 * i);
            fcsOk = crc == sent;
        }
        if (top >= IP) ipOk = Checksum(Bytes(wire.begin() + ipStart, wire.begin() + ipStart + 20)) == 0;
        if (top >= TCP) {
            Bytes ips;
            if (top >= IP) ips.assign(wire.begin() + ipStart + 12, wire.begin() + ipStart + 20);
            else { PutAll(ips, MY_IP, 4); PutAll(ips, SERVER_IP, 4); }
            Bytes segment(wire.begin() + tcpStart, wire.begin() + tcpStart + 20 + text.size());
            tcpOk = Checksum(WithPseudoHeader(ips, segment)) == 0;
        }

        // ---- DRAW ----
        BeginDrawing();
        ClearBackground(Color{ 18, 19, 25, 255 });
        DrawText("type a message:", 24, 14, 16, GRAY);
        DrawText(TextFormat("%s_", text.c_str()), 24, 34, 24, RAYWHITE);

        // Дугтуйнууд: гаднаас дотогш
        const char* envelope[] = { "your text", "TCP: ports, order", "IP: address in the world", "ETHERNET: address in this room" };
        for (int l = top; l >= APP; l--) {
            int inset = (top - l) * 24;
            Rectangle r = { 24.0f + inset * 6, 74.0f + inset, 912.0f - inset * 6, 124.0f - inset * 1.2f };
            DrawRectangleRec(r, Fade(LAYER_COLOR[l], 0.35f));
            DrawRectangleLinesEx(r, 2, LAYER_COLOR[l]);
            DrawText(envelope[l], (int)r.x + 8, (int)r.y + 5, 16, RAYWHITE);
        }

        // Byte-ууд
        const Field* hf = hover == -1 ? nullptr : FieldAt(fields, hover);
        for (int i = 0; i < (int)wire.size(); i++) {
            int x = GRID_X + i % COLS * CELL_W, y = GRID_Y + i / COLS * CELL_H;
            const Field* f = FieldAt(fields, i);
            bool same = hf && f == hf;
            DrawRectangle(x + 1, y + 1, CELL_W - 2, CELL_H - 2, Fade(LAYER_COLOR[f->layer], same ? 1.0f : 0.5f));
            if (wire[i] != good[i]) DrawRectangleLinesEx({ (float)x, (float)y, (float)CELL_W, (float)CELL_H }, 3, RED);
            DrawText(TextFormat("%02X", wire[i]), x + 8, y + 6, 16, RAYWHITE);
        }

        // Баруун тал: шалгалт ба хэмжээ
        int px = 660;
        DrawText("receiver checks:", px, 218, 16, GRAY);
        DrawCheck("Ethernet FCS", top >= ETHERNET, fcsOk, px, 242);
        DrawCheck("IP checksum",  top >= IP, ipOk, px, 266);
        DrawCheck("TCP checksum", top >= TCP, tcpOk, px, 290);
        if (!fcsOk || !ipOk || !tcpOk) DrawText("packet thrown away", px, 316, 18, RED);
        DrawText(TextFormat("your text: %d bytes", (int)text.size()), px, 354, 18, LAYER_COLOR[APP]);
        DrawText(TextFormat("total: %d bytes", (int)wire.size()), px, 378, 18, RAYWHITE);

        // Хулганы доорх талбар
        if (hf) {
            DrawText(TextFormat("%s:  %s", LAYER_NAME[hf->layer], hf->name), 24, 440, 22, LAYER_COLOR[hf->layer]);
            DrawText(hf->meaning, 24, 468, 18, RAYWHITE);
        } else {
            DrawText("move the mouse over a byte", 24, 440, 20, GRAY);
        }
        DrawText("type  BACKSPACE  UP/DOWN: layers  click byte: break 1 bit  F5: repair", 24, SCREEN_H - 26, 16, GRAY);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
