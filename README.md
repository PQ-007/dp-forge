# DP club

Компьютер, програм, тоглоом, AI, интернет **дотроо хэрхэн ажилладаг вэ** гэдгийг ойлгох улирал. Долоо хоног бүр багш жишээ програм (`lessons/`) нэмнэ: ажиллуулж, тоог нь өөрчилж, кодыг нь уншиж ойлгоно. Хэрэгсэл: C++ ба [raylib](https://www.raylib.com/).

Бүтэн хөтөлбөр: <https://bright-starship-8e8a16.netlify.app/>

## Бүтэц

```text
dp-forge/
├── lessons/           БАГШ  долоо хоног бүрийн жишээ: ажиллуулж, өөрчилж, уншиж ойл
│   ├── week02/              C++ ба game loop
│   ├── week03/              вектор, физик, tile map
│   ├── week04/              тоглоомын AI: зам хайх, state machine, machine learning, neural network
│   └── week05/              интернет: пакет, давхарга, TCP/UDP, HTTP
├── engine/            БАГШ  хэд хэдэн хичээлд хэрэглэгддэг код: physics, tilemap
├── bots/              ★ ТА  тэмцээний bot (6-р долоо хоног)
├── CMakeLists.txt     БАГШ  бүгдийг build хийнэ (raylib-г автоматаар татна)
├── SETUP-WINDOWS.md         Windows дээр суулгах заавар (VS Code)
└── CHEATSHEET.txt           git, build командуудын товч жагсаалт
```

## Дүрэм

1. **`lessons/` доторх кодыг засаж туршиж болно:** тоо өөрчлөх, шинэ мөр нэмэх. Эвдэрвэл `git restore .` хийгээд дахин эхэл.
2. **Багшийн шинэчлэл татахын өмнө** өөрчлөлтөө commit хий эсвэл `git restore .` хий.
3. **`engine/`, `CMakeLists.txt`-г бүү засаарай.**

## 1. Суулгах (нэг удаа)

| OS | Хэрэгтэй зүйл |
|---|---|
| **Windows** | VS Code + Build Tools (compiler) + Git + CMake. Алхам алхмаар: **[SETUP-WINDOWS.md](SETUP-WINDOWS.md)** |
| **macOS** | Terminal дээр `xcode-select --install`, дараа нь `brew install cmake` |
| **Linux (Ubuntu)** | `sudo apt install build-essential cmake git libx11-dev libxrandr-dev libxinerama-dev libxcursor-dev libxi-dev libgl1-mesa-dev` |
| **Linux (Fedora)** | `sudo dnf install gcc-c++ cmake git libX11-devel libXrandr-devel libXinerama-devel libXcursor-devel libXi-devel mesa-libGL-devel` |

## 2. Fork → clone

1. GitHub дээр энэ repo-г **Fork** хийнэ.
2. Өөрийн хуулбараа татна:
   ```bash
   git clone https://github.com/<ТАНЫ_НЭР>/dp-forge.git
   cd dp-forge
   git remote add upstream https://github.com/PQ-007/dp-forge.git   # нэг удаа
   ```

## 3. Build ба ажиллуулах

**Windows (VS Code):** [SETUP-WINDOWS.md](SETUP-WINDOWS.md)-ийн Б4–Б7 алхам (`F7` build, `Shift+F5` ажиллуулах).

**macOS / Linux (терминал):**

```bash
cmake -S . -B build          # анх удаа raylib-г татна (хэдэн минут)
cmake --build build
```

Ажиллуулах:

```bash
./build/w02_hello         # долоо хоног 2: w02_window, w02_move, w02_delta …
./build/w03_jump          # долоо хоног 3: w03_vectors, w03_gravity, w03_platforms, w03_tilemap, w03_tiny_swords
./build/w04_pathfinding   # долоо хоног 4: w04_flowfield, w04_fsm, w04_evolution, w04_neural
./build/w05_packets       # долоо хоног 5: w05_layers, w05_tcp, w05_http
```

VS Code: **Ctrl+Shift+P → CMake: Set Launch/Debug Target** → програмаа сонгоод **Shift+F5**.

## 4. Долоо хоног бүр

```bash
git pull --no-edit upstream main   # багшийн шинэ жишээ, блокуудыг татах
# build хийнэ (VS Code: F7)
git add .
git commit -m "Нэмсэн зүйлээ бич"
git push                   # өөрийн fork руу илгээх
```

Бүх командын товч жагсаалт: **[CHEATSHEET.txt](CHEATSHEET.txt)**

## Долоо хоногууд

| # | Сэдэв | Хуудас |
|---|---|---|
| 0 | Компьютер, CS гэж юу вэ | |
| 1 | NAND-аас компьютер угсрах (NandGame) | |
| 2 | C++ ба game loop: код машин код болж, дэлгэц дээр хөдлөх | [lessons/week02](lessons/week02/README.md) |
| 3 | Вектор ба физик: үсрэлт, таталцал, мөргөлдөөн, tile map | [lessons/week03](lessons/week03/README.md) |
| 4 | Тоглоомын AI: түүх, зам хайх, шийдвэр гаргах, machine learning, neural network | [lessons/week04](lessons/week04/README.md) |
| 5 | Интернет хэрхэн ажилладаг: пакет, router, давхарга, TCP/UDP, DNS, HTTP | [lessons/week05](lessons/week05/README.md) |
| 6 | Тэмцээн #1: grid bot | [bots/](bots/README.md) |
| 7 | Client ба server | |
| 8 | Lag ба sync | |
| 9 | LLM хэрхэн ажилладаг, AI-г хэрэгсэл болгох | |
| 10 | Төсөл ба showcase | |
