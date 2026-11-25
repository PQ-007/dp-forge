# DP club

Энэ repo бол **таны өөрийн тоглоомын суурь**. Fork хийсэн мөчөөс эхлэн `game/` хавтас бол **таных**: ямар тоглоом хийхээ өөрөө шийднэ.

Багш долоо хоног бүр шинэ жишээ (`lessons/`), шинэ барилгын блок (`engine/`) нэмнэ. Та тэдгээрийг өөрийн тоглоомдоо холбож, улирлын төгсгөлд game jam-д өөрийн тоглоомтойгоо орно. Хэрэгсэл: C++ ба [raylib](https://www.raylib.com/).

Бүтэн хөтөлбөр: <https://bright-starship-8e8a16.netlify.app/>

## Бүтэц

```text
dp-forge/
├── lessons/           БАГШ  долоо хоног бүрийн жишээ: уншиж, ажиллуулж, хуулж ав
│   ├── week02/              C++ ба game loop
│   └── week03/              вектор, физик, tile map, Tiny Swords tileset
├── engine/            БАГШ  тоглоомын суурь блокууд: physics, tilemap
├── game/              ★ ТА  таны тоглоом
│   ├── src/                 код (main.cpp, player.cpp, config.h …)
│   └── assets/              зураг, дуу
├── bots/                    8-р долоо хоногийн тэмцээн
├── CMakeLists.txt     БАГШ  бүгдийг build хийнэ (raylib-г автоматаар татна)
├── SETUP-WINDOWS.md         Windows дээр суулгах заавар (VS Code)
├── CHEATSHEET.txt           git, build командуудын товч жагсаалт
└── HOW-TO-CODE.md           game/ дотор код бичих заавар (юуг хаана, ямар дарааллаар)
```

## Дүрэм

1. **Зөвхөн `game/` дотор код бич** (8-р долоо хоногоос `bots/my_bot.cpp` ч гэсэн).
2. **`lessons/`, `engine/`, `CMakeLists.txt`-г бүү засаарай.** Өөрчлөх хэрэгтэй бол файлыг `game/src/` руу хуулж аваад тэнд засна. Тэгвэл багшийн шинэчлэлийг татахад conflict хэзээ ч гарахгүй.
3. **`game/src/` дотор шинэ `.cpp` файл, дэд хавтас** үүсгэж болно. Бүгд автоматаар build-д орно.
4. **Зураг, дууг `game/assets/`-д** хийгээд `LoadTexture(ASSETS_DIR "hero.png")` гэж ачаална.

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
./build/game              # таны тоглоом
./build/w02_hello         # долоо хоног 2: w02_window, w02_move, w02_delta …
./build/w03_jump          # долоо хоног 3: w03_vectors, w03_gravity, w03_platforms, w03_tilemap, w03_tiny_swords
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

Тоглоомдоо шинэ зүйл нэмэх заавар (зоос, дайсан…): **[HOW-TO-CODE.md](HOW-TO-CODE.md)**

## Долоо хоногууд

| # | Сэдэв | Хуудас |
|---|---|---|
| 2 | C++ ба game loop | [lessons/week02](lessons/week02/README.md) |
| 3 | Вектор ба физик: үсрэлт, таталцал, мөргөлдөөн, tile map, tileset | [lessons/week03](lessons/week03/README.md) |
