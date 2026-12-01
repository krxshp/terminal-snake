# Terminal Snake

A terminal snake game written in C++. The snake moves on a bordered grid, eats food, and grows. Regular food is worth 1 point, `@` is worth 5, and `&` is worth 10. Running into yourself ends the game. Filling the board wins.

# Controls

- W / A / S / D — move up, left, down, and right
- Space — stop

# How to build

You need a C++ compiler. On Linux or macOS you also need ncurses.

```bash
make
./Project
```

On Windows, the makefile builds with the Windows console API instead of ncurses, so no extra library is required:

```bash
make
Project.exe
```

# Tests

The `objPosArrayList` unit tests live in `objPosArrayList_TestSuite/`:

```bash
cd objPosArrayList_TestSuite
make
./ALTester
```

# Repo layout

- `Project.cpp` — main loop, drawing, and food pickup
- `Player.cpp` / `Player.h` — snake movement and growth
- `Food.cpp` / `Food.h` — food bucket and spawning
- `GameMechs.cpp` / `GameMechs.h` — board size, score, and win / lose state
- `objPos` and `objPosArrayList` — positions and the snake / food lists
- `MacUILib` — terminal input and output for Windows and POSIX
- `objPosArrayList_TestSuite/` — unit tests for the array list
