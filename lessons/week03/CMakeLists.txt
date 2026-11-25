# Долоо хоног 3: вектор ба физик (үсрэлт, таталцал, мөргөлдөөн)
dp_raylib_app(w03_vectors   01_vectors/main.cpp)
dp_raylib_app(w03_gravity   02_gravity/main.cpp)
dp_raylib_app(w03_jump      03_jump/main.cpp)
dp_raylib_app(w03_platforms 04_platforms/main.cpp)
dp_raylib_app(w03_tilemap   05_tilemap/main.cpp)
target_link_libraries(w03_tilemap PRIVATE engine)   # engine/physics, engine/tilemap

# Жинхэнэ tileset-тэй tile map (зураг: 06_tiny_swords/assets/, Tiny Swords)
dp_raylib_app(w03_tiny_swords 06_tiny_swords/main.cpp)
target_compile_definitions(w03_tiny_swords PRIVATE ASSETS_DIR="${CMAKE_CURRENT_SOURCE_DIR}/06_tiny_swords/assets/")
