# Lane Drift

![Two maps · Choose a road  /  Local play · Solo or two players  /  High scores · Top five solo runs](.github/images/guide.svg)

Lane Drift is a 2D arcade driving game built with C++ and SFML. Dodge traffic on either of two maps, chase a high score in solo mode, or race another player on the same keyboard.

[**Windows build and asset setup**](https://github.com/aliabdullah-se/Lane-Drift/releases/tag/v1.0.0) · Extract the Windows ZIP and copy `assets/` from the tagged source archive beside `LaneDrift.exe`.

## Screenshots

<img src=".github/images/gameplay.jpg" alt="Solo run on the grass map. The yellow player car passes white traffic on a five-lane road with the score shown at top left." width="100%">

| Main menu | Map selection |
| --- | --- |
| <img src=".github/images/menu.jpg" alt="Main menu with New Game, Resume, High Scores, Settings and Exit buttons" width="100%"> | <img src=".github/images/maps.jpg" alt="Map screen with a grass map and a desert map" width="100%"> |

## Build on Windows

Use MinGW-w64 and the matching SFML 2.x package. Set the local SDK path before building. [SFML 2.x toolchain downloads](https://www.sfml-dev.org/download/sfml/2.6.2/)

From the repository root in PowerShell, compile the icon resource, build the game, and include the SFML runtime DLL directory on the current PATH.

```powershell
$sfml = 'C:\path\to\SFML'
New-Item -ItemType Directory -Force build | Out-Null
windres resource.rc -O coff build/resource.o
g++ -std=c++17 -I "$sfml\include" main.cpp game.cpp build/resource.o -L "$sfml\lib" -lsfml-graphics -lsfml-window -lsfml-audio -lsfml-system -mwindows -o build/LaneDrift.exe
$env:PATH = "$sfml\bin;$env:PATH"
.\build\LaneDrift.exe
```

Keep the repository root as the working directory so the game can locate its `assets/` folder and local save files.

## Controls

| Mode | Input |
| --- | --- |
| Solo | Arrow keys move the car |
| Two players | Player 1 uses `W`, `A`, `S`, `D`. Player 2 uses the arrow keys |
| Active run | `Esc` opens the pause menu |
| Menus | Click to select a map, mode, or option |
| Results screen | `R` replays. `Esc` returns to the menu |

## Scores and saved runs

The game writes its high-score table to `highscores.txt` and uses `savedgame.txt` for an in-progress run. The pause menu saves when returning to the main menu. Loading a saved run consumes that snapshot.

## A score to beat

If the saved table is `120, 100, 90, 65, 40`, another 40 leaves it alone. A 70 replaces the cutoff and sorts into fourth place. See `highscores` in [game.cpp](game.cpp) for the two sorting passes.

| Player car | Second player |
| --- | --- |
| <img src="assets/cars/yellow%20car.png" alt="Yellow car sprite" width="68"> | <img src="assets/cars/blue%20car.png" alt="Blue car sprite" width="68"> |

## Troubleshooting

| Symptom | First check |
| --- | --- |
| The compiler cannot find SFML headers | Confirm that `$sfml` points to the directory containing both `include` and `lib`. |
| The executable reports a missing DLL | Launch from the same PowerShell session where you added the SFML binary directory to PATH. |
| The menu opens with missing artwork | Launch from the checkout root. The relative paths in [game.cpp](game.cpp) depend on that directory. |
| Resume is unavailable on a second attempt | Loading consumes the snapshot. Pause and return to the menu to save a new one. |

## Project files

- [`main.cpp`](main.cpp) starts the app.
- [`game.cpp`](game.cpp) contains the screens, game loops, collision checks, and local persistence.
- [`game.h`](game.h) declares the functions shared with the entry point.
- [`assets/`](assets/) contains the sprites, maps, fonts, and sound effects.
- [`resource.rc`](resource.rc) adds the Windows executable icon.

[MIT License](LICENSE)
