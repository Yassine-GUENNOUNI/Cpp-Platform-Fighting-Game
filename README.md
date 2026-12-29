# C++ Platform Fighting Game

A two-player 2D platform fighting game developed as a collaborative programming coursework project (APRO) at École des Ponts. Players control dinosaur characters on a shared platform, using movement, attacks and dodges to knock each other out of the arena.

## Features

- Local two-player keyboard controls.
- Vector-based movement with gravity, friction and jumping.
- Directional attacks with hitboxes, timing and knockback.
- Damage percentages, limited lives, respawning and temporary invincibility.
- Sprite-based animation for movement, attacks and dodging.

## Code structure

| File | Responsibility |
| --- | --- |
| `main.cpp` | Game initialisation, keyboard input and main loop |
| `character.h`, `character.cpp` | Character state, movement, animation and respawning |
| `attack.h`, `attack.cpp` | Attack definitions, hit detection, timing and knockback |
| `vector.h`, `vector.cpp` | Two-dimensional vector operations |
| `stage.h`, `stage.cpp` | Arena geometry and display |
| `CMakeLists.txt` | Build configuration |
| `TREX_*.png` | Supplied character sprites |

## Controls

| Action | Player 1 | Player 2 |
| --- | --- | --- |
| Move left / right | Q / D | K / M |
| Jump / fast fall | Z / S | O / L |
| Attack | A | P |
| Dodge | E | I |

## Build and run

The project uses C++, CMake and the Imagine++ graphics and images libraries. Install these dependencies and ensure CMake can locate the Imagine package (for example, by setting `CMAKE_PREFIX_PATH` to the dependency installation prefix). The original build configuration was retained.

From the project root:

```sh
cmake -S . -B build
cmake --build build
```

Run the generated `ProjetAPRO` executable; its location may vary depending on the CMake generator and platform. The image files included in this repository are required.

## Authors

Vincent Cannizzaro and Yassine Guennouni Assimi.

We developed this game as part of the C++ Advanced Programming (APRO) course at École des Ponts.

This repository contains the final version of our coursework, which I am sharing as part of my academic portfolio.
