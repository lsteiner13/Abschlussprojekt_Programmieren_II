# Abschlussprojekt Programmieren II

C++17 project using [Eigen](https://eigen.tuxfamily.org/) for linear algebra and
[MCIGraph](thirdparty/MCIGraph) (raylib 5.0 wrapper) for graphics.

## Prerequisites

- **Windows x64 with MinGW-w64 / [w64devkit](https://github.com/MrP123/w64devkit_minimal)**
  (`g++` and `make` must be on `PATH`).
- Nothing else has to be compiled beforehand. The vendored third-party files are
  reduced to what is needed:
  - **Eigen** (`thirdparty/eigen-5.0.1/Eigen/`) is header-only.
  - **MCIGraph** (`thirdparty/MCIGraph/mcigraph.hpp`) is header-only, but needs
    raylib. The prebuilt Windows x64 MinGW static library and public header are
    `thirdparty/MCIGraph/thirdparty/raylib-5.0/src/libraylib.a` and `raylib.h`.

## Build & run

Run all commands from the repository root:

```sh
make            # release build (default)
make debug      # debug build (-O0 -g)
make run        # build release and start the program
make clean      # delete the build/ directory
```

The executable is written to:

- release: `build/release/abschlussprojekt_programmieren_2.exe`
- debug: `build/debug/abschlussprojekt_programmieren_2.exe`

You can override the executable name with `make TARGET=other_name`.

No `tiles` folder is needed: `src/main.cpp` defines
`IGNORE_MISSING_TILES_FOLDER` before including `mcigraph.hpp`, so MCIGraph
starts without the tile set (it only logs a warning).

## How it is built

The Makefile compiles every `src/**/*.cpp` with:

- include paths (as system includes, so third-party warnings stay quiet):
  `thirdparty/eigen-5.0.1`, `thirdparty/MCIGraph`,
  `thirdparty/MCIGraph/thirdparty/raylib-5.0/src`
- compiler flags: `-Wall -Werror -Wno-error=sign-compare -Wno-error=narrowing
  -std=c++17 -O2` (debug swaps `-O2` for `-O0 -g -DDEBUG`)
- link flags: `-Lthirdparty/MCIGraph/thirdparty/raylib-5.0/src -lraylib -lgdi32
  -lwinmm -lopengl32 -lpthread` and static runtime flags
  (`-static -static-libgcc -static-libstdc++`)
- object files and auto-generated dependency files under `build/<build>/obj/`

Use Eigen with `#include <Eigen/Dense>` and MCIGraph with
`#include "mcigraph.hpp"`. Define `IGNORE_MISSING_TILES_FOLDER` before including
`mcigraph.hpp` in every source file that uses it (see `src/main.cpp` for a
minimal example).