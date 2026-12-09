# GitHub Repository "About" Section

* **Description:** A fast-paced 2D arcade lane-dodging racing game built in C++ and SFML, featuring dynamic weather, progressive difficulty, custom audio, and persistent high scores.
* **Topics:** `cpp` `sfml` `2d-game` `arcade-game` `racing-game` `gamedev` `windows` `mingw`

---

# 🏎️ Lane Drift

**Lane Drift** is an endless 2D arcade highway-dodging game built from scratch in **C++** using **SFML 2.x**. Weave through oncoming traffic across multi-lane highways, survive dynamic weather shifts, collect boosts, and push your reflexes to set new high scores.

---

## ✨ Features

* **Responsive Arcade Controls:** Smooth lane-switching and acceleration mechanics tuned for high-speed dodging.
* **Dynamic Traffic & Difficulty Scaling:** Traffic density, vehicle speeds, and obstacle patterns intensify as your score and distance climb.
* **Persistent High Scores & Save State:** Automatically tracks top scores (`highscores.txt`) and supports saving/resuming runs (`savedgame.txt`).
* **Custom Audio & Visuals:** Complete sound effects, background music, custom Windows executable icon (`game.ico`), and stylized 2D sprites/assets.
* **State-Driven Architecture:** Cleanly separated main menu, active gameplay, pause/save states, and game-over screens.

---

## 🛠️ Tech Stack

* **Language:** C++ (C++17)
* **Multimedia & Graphics Library:** [SFML 2.x](https://www.sfml-dev.org/) (`sfml-graphics`, `sfml-window`, `sfml-audio`, `sfml-system`)
* **Compiler / Toolchain:** MinGW-w64 (`g++`) on Windows

---

## 📂 Project Structure

```text
Lane-Drift/
├── assets/             # Sprites, fonts, and audio files
├── main.cpp            # Application entry point and window/state initialization
├── game.cpp            # Core game loop, physics, collision detection, and rendering
├── game.h              # Class definitions, constants, and state declarations
├── resource.rc         # Windows resource script for executable metadata & icon
├── resource.o          # Pre-compiled Windows icon resource
├── game.ico            # Application icon
├── sfml-*-2.dll        # Required SFML 2.x runtime libraries
├── openal32.dll        # Required OpenAL audio runtime library
└── .gitignore          # Excludes local save/score .txt files and build artifacts
```

---

## 🚀 Getting Started (Build & Run on Windows)

### Prerequisites
1. **MinGW-w64 (`g++`)** installed and added to your system `PATH`.
2. **SFML 2.x (GCC/MinGW version)** installed on your machine.

### Compilation
Open Command Prompt (`cmd`) or PowerShell in the repository root directory and compile using `g++`:

**If SFML is inside your MinGW `include` and `lib` directories:**
```cmd
g++ main.cpp game.cpp resource.o -o LaneDrift.exe -lsfml-graphics -lsfml-window -lsfml-audio -lsfml-system -mwindows
```

**If SFML is located in a standalone folder (e.g., `C:\SFML`):**
```cmd
g++ main.cpp game.cpp resource.o -o LaneDrift.exe -I"C:\SFML\include" -L"C:\SFML\lib" -lsfml-graphics -lsfml-window -lsfml-audio -lsfml-system -mwindows
```
*(Omit `-mwindows` if you want to keep the console window open for debug output.)*

### Running the Game
Run the compiled executable directly from the root directory so it can locate the `assets/` folder and `.dll` files:
```cmd
LaneDrift.exe
```

---

## 🎮 Controls

| Key | Action |
| :--- | :--- |
| **`Left` / `Right` Arrow** or **`A` / `D`** | Switch lanes |
| **`Up` / `Down` Arrow** or **`W` / `S`** | Adjust speed |
| **`P`** or **`Esc`** | Pause / Save menu |
| **`Enter`** | Select menu option / Restart |

---

## 📄 License

This project is open-source and available under the [MIT License](LICENSE).
