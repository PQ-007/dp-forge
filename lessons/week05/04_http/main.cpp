// Долоо хоног 5 · 4: Жинхэнэ интернет — хөтөчийн (browser) хийдэг ажлыг гараар хийх
//
// Симуляц биш! Энэ програм жинхэнэ сервертэй холбогдож вэб хуудас татна:
//   1) DNS      нэр → IP хаяг                 "example.com" → 104.20.…
//   2) CONNECT  TCP гар барилт                IP хаяг + port 80
//   3) REQUEST  текст илгээх                  "GET / HTTP/1.1 …"
//   4) RESPONSE хариуг хэсэг хэсгээр нь унших  "HTTP/1.1 200 OK …" + HTML
//
// Ажиллуулах: ./build/w05_http              (хаяг асууна)
//             ./build/w05_http example.com
//
// Анхаар: энэ бол HTTP, шифрлэлтгүй. HTTPS = яг үүн дээр TLS (шифрлэлт) нэмсэн нь.
// Одоо ихэнх сайт HTTP-ээр орвол «https руу оч» (301) гэж л хариулна. github.com-оор туршаад үз.

#ifdef _WIN32                 // Windows дээр сүлжээний функцүүд өөр файлд байдаг
  #define NOMINMAX
  #include <winsock2.h>
  #include <ws2tcpip.h>
  typedef SOCKET Socket;
  const Socket NO_SOCKET = INVALID_SOCKET;
  void CloseSocket(Socket s) { closesocket(s); }
#else                         // Linux, macOS
  #include <netdb.h>
  #include <sys/socket.h>
  #include <sys/time.h>
  #include <unistd.h>
  typedef int Socket;
  const Socket NO_SOCKET = -1;
  void CloseSocket(Socket s) { close(s); }
#endif

#include <chrono>
#include <iomanip>
#include <iostream>
#include <string>

const char*  PORT = "80";            // 80 = HTTP, 443 = HTTPS
const int    WAIT_SECONDS = 10;      // хариу ирэхгүй бол хэдэн секундийн дараа болих
const size_t MAX_BYTES = 1000000;    // хэт том хуудсыг бүтэн татахгүй
const size_t SHOW_BODY = 600;        // HTML-ийн эхний хэдэн тэмдэгтийг харуулах

// Хугацаа хэмжигч (миллисекунд)
typedef std::chrono::steady_clock Clock;
double MsSince(Clock::time_point start) {
    return std::chrono::duration<double, std::milli>(Clock::now() - start).count();
}

std::string AddressText(const addrinfo* a) {
    char ip[NI_MAXHOST];
    if (getnameinfo(a->ai_addr, (socklen_t)a->ai_addrlen, ip, sizeof(ip), nullptr, 0, NI_NUMERICHOST) != 0) return "?";
    return ip;
}

// Серверээс ирсэн текстийг шууд хэвлэвэл терминалыг эвдэх удирдах тэмдэгт байж болно → «.» болгоно
std::string Printable(std::string s) {
    for (char& c : s) {
        unsigned char u = (unsigned char)c;
        if ((u < 32 && c != '\n' && c != '\t') || u == 127) c = (c == '\r') ? ' ' : '.';
    }
    return s;
}

void SetWaitLimit(Socket s) {
#ifdef _WIN32
    DWORD limit = WAIT_SECONDS * 1000;
#else
    timeval limit = { WAIT_SECONDS, 0 };
#endif
    setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, (const char*)&limit, sizeof(limit));
}

int Run(std::string address) {
    // "http://example.com/page" → host = "example.com", path = "/page"
    size_t scheme = address.find("://");
    if (scheme != std::string::npos) address = address.substr(scheme + 3);
    size_t slash = address.find('/');
    std::string host = address.substr(0, slash);
    std::string path = slash == std::string::npos ? "/" : address.substr(slash);
    std::cout << std::fixed << std::setprecision(1);

    // ---- 1. DNS: нэрийг IP хаяг болгох ----
    std::cout << "\n[1] DNS: what is the IP address of " << host << "?\n";
    addrinfo hints = {};
    hints.ai_socktype = SOCK_STREAM;          // TCP
    addrinfo* list = nullptr;
    Clock::time_point start = Clock::now();
    if (getaddrinfo(host.c_str(), PORT, &hints, &list) != 0) {
        std::cout << "    Not found. Check the name and your internet connection.\n";
        return 1;
    }
    double dnsMs = MsSince(start);
    for (addrinfo* a = list; a; a = a->ai_next)
        std::cout << "    " << (a->ai_family == AF_INET6 ? "IPv6  " : "IPv4  ") << AddressText(a) << "\n";
    std::cout << "    took " << dnsMs << " ms\n";

    // ---- 2. TCP холболт: IPv4-ээ эхэлж, болохгүй бол IPv6-аар ----
    std::cout << "\n[2] TCP: connect to port " << PORT << " (SYN, SYN-ACK, ACK)\n";
    Socket s = NO_SOCKET;
    double connectMs = 0;
    for (int family : { AF_INET, AF_INET6 })
        for (addrinfo* a = list; a && s == NO_SOCKET; a = a->ai_next) {
            if (a->ai_family != family) continue;
            s = socket(a->ai_family, a->ai_socktype, a->ai_protocol);
            if (s == NO_SOCKET) continue;
            start = Clock::now();
            if (connect(s, a->ai_addr, (socklen_t)a->ai_addrlen) == 0) {
                connectMs = MsSince(start);
                std::cout << "    connected to " << AddressText(a) << "\n";
            } else {
                std::cout << "    " << AddressText(a) << " did not answer\n";
                CloseSocket(s);
                s = NO_SOCKET;
            }
        }
    freeaddrinfo(list);
    if (s == NO_SOCKET) { std::cout << "    Could not connect.\n"; return 1; }
    std::cout << "    took " << connectMs << " ms  (about one trip there and back)\n";
    SetWaitLimit(s);

    // ---- 3. HTTP хүсэлт: зүгээр л текст! Хоосон мөр = «хүсэлт дууслаа» ----
    std::string request =
        "GET " + path + " HTTP/1.1\r\n"
        "Host: " + host + "\r\n"
        "Connection: close\r\n"
        "\r\n";
    std::cout << "\n[3] HTTP request: we send " << request.size() << " bytes of text\n" << Printable(request);
    start = Clock::now();
    for (size_t sent = 0; sent < request.size();) {
        int n = (int)send(s, request.data() + sent, (int)(request.size() - sent), 0);
        if (n <= 0) { std::cout << "    Sending failed.\n"; CloseSocket(s); return 1; }
        sent += n;
    }

    // ---- 4. Хариу: TCP урсгалыг хэсэг хэсгээр нь уншина ----
    std::cout << "[4] HTTP response: arrives in pieces\n";
    std::string response;
    char buffer[4096];
    int pieces = 0;
    while (response.size() < MAX_BYTES) {
        int n = (int)recv(s, buffer, sizeof(buffer), 0);     // 0 = сервер хаасан, < 0 = алдаа эсвэл хугацаа хэтэрсэн
        if (n < 0) std::cout << "    (stopped: error or no answer for " << WAIT_SECONDS << " s)\n";
        if (n <= 0) break;
        pieces++;
        if (pieces <= 8) std::cout << "    piece " << pieces << ": " << n << " bytes, at " << MsSince(start) << " ms\n";
        response.append(buffer, n);
    }
    CloseSocket(s);
    std::cout << "    total: " << response.size() << " bytes in " << pieces << " pieces\n";
    if (response.empty()) return 1;

    // Header ба body-г хоосон мөр тусгаарлана
    size_t split = response.find("\r\n\r\n");
    std::string headers = response.substr(0, split);
    std::string body = split == std::string::npos ? "" : response.substr(split + 4);
    std::cout << "\n--- HEADERS ---\n" << Printable(headers) << "\n";
    std::cout << "\n--- BODY (first " << SHOW_BODY << " characters) ---\n" << Printable(body.substr(0, SHOW_BODY)) << "\n";
    std::cout << "\nA browser would now turn this text into a page.\n";
    return 0;
}

int main(int argc, char** argv) {
#ifdef _WIN32
    WSADATA data;                     // Windows дээр сүлжээг эхлээд «асаана»
    if (WSAStartup(MAKEWORD(2, 2), &data) != 0) { std::cout << "Network start failed\n"; return 1; }
#endif
    std::string address = argc > 1 ? argv[1] : "";
    if (address.empty()) {
        std::cout << "Address (Enter = example.com): ";
        std::getline(std::cin, address);
        address = address.substr(0, address.find_first_of(" \t\r"));
        if (address.empty()) address = "example.com";
    }
    int result = Run(address);
#ifdef _WIN32
    WSACleanup();
#endif
    return result;
}
