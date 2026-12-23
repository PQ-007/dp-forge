# Долоо хоног 5: интернет хэрхэн ажилладаг (пакет, давхарга, TCP/UDP, HTTP)
dp_raylib_app(w05_packets 01_packets/main.cpp)
dp_raylib_app(w05_layers  02_layers/main.cpp)
dp_raylib_app(w05_tcp     03_tcp_udp/main.cpp)

add_executable(w05_http 04_http/main.cpp)        # raylib хэрэггүй: терминал + жинхэнэ сүлжээ
if (WIN32)
  target_link_libraries(w05_http PRIVATE ws2_32) # Windows-ийн сүлжээний сан
endif()
