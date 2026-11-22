# Долоо хоног 3: вектор ба физик (үсрэлт, таталцал, мөргөлдөөн)
dp_raylib_app(w03_vectors   01_vectors/main.cpp)
dp_raylib_app(w03_gravity   02_gravity/main.cpp)
dp_raylib_app(w03_jump      03_jump/main.cpp)
dp_raylib_app(w03_platforms 04_platforms/main.cpp)
dp_raylib_app(w03_tilemap   05_tilemap/main.cpp)
target_link_libraries(w03_tilemap PRIVATE engine)   # engine/physics, engine/tilemap
