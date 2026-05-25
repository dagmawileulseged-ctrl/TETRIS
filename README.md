# Tetris — C++ & Raylib

A classic Tetris clone built in C++ using the [Raylib](https://www.raylib.com/) game library. Runs on Windows (tested on Windows 10 and 11).

<p align="center">
  <img src="preview.jpg" alt="Tetris gameplay preview" width="500">
</p>

---

## Features

- All 7 standard Tetris pieces: I, O, T, L, J, S, Z
- Piece rotation with collision detection
- Row clearing with score tracking
- High score saved between sessions (`highscore.txt`)
- Next-piece preview panel
- Game over screen with final score

## Controls

| Key | Action |
|-----|--------|
| ← / → | Move piece left / right |
| ↑ | Rotate piece |
| ↓ | Soft drop |

## Project Structure

```
tetris/
├── main.cpp          # Main game (work-in-progress version)
├── test.cpp          # Refactored version with improved architecture
├── Makefile          # Build system (raylib Makefile template)
├── highscore.txt     # Persistent high score (auto-created)
├── preview.jpg       # Screenshot
└── LICENSE           # MIT License
```

> `test.cpp` is a cleaner refactor of `main.cpp` with a `GameState` enum, proper color-coded pieces, a visual next-block preview, and improved rotation logic. To build from it, change `OBJS` in the Makefile to `test.cpp`.

## Prerequisites

- [Raylib 4.5](https://github.com/raysan5/raylib/releases/tag/4.5.0)
- [w64devkit](https://github.com/skeeto/w64devkit) (MinGW-based C++ compiler for Windows)

## Building

### Windows

1. Install Raylib following the [official instructions](https://github.com/raysan5/raylib/wiki/Working-on-Windows).
2. Ensure `w64devkit/bin` is in your `PATH` (or update `COMPILER_PATH` in the Makefile).
3. In the project directory, run:

```bash
mingw32-make
```

This produces `game.exe`.

### Customizing the Makefile

| Variable | Default | Purpose |
|---|---|---|
| `COMPILER_PATH` | `C:/raylib/w64devkit/bin` | Path to your MinGW compiler |
| `RAYLIB_PATH` | `../..` | Path to your raylib installation |
| `BUILD_MODE` | `RELEASE` | `DEBUG` or `RELEASE` |
| `OBJS` | `main.cpp` | Source file to compile |

## License

This project is licensed under the MIT License — see [LICENSE](LICENSE) for details.
