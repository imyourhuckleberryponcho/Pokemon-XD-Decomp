# Pokémon XD: Gale of Darkness — Decompilation

A matching decompilation of **Pokémon XD: Gale of Darkness** (GameCube, USA, `GXXE01`).

The goal is C/C++ source code that compiles, with the original Metrowerks CodeWarrior compiler, to a
byte-identical copy of the retail game executable (`main.dol`). Once the code is understood well enough, it
can serve as the basis for ports, mods and documentation of the game's systems.

This repository contains **no game assets, ROMs, ISOs or executables**. You need your own legally obtained
copy of the game to build it.

## Progress

[![Progress map: one square per source file, sized by code size. Green = fully matched, blue = in progress.](progress.svg)](https://imyourhuckleberryponcho.github.io/Pokemon-XD-Decomp/progress.html)

Each square is one source file, sized by how much code it contains. Click the map for an interactive
version where hovering a square shows the file name and how much of it matches.

| | |
|---|---|
| Code matched (byte-identical functions) | 100.0% |
| Code linked (complete files built from source) | 100.0% |
| Game code matched | 100.0% |
| Supporting SDK / runtime libraries | 100.0% |

Last updated 2026-12-26.

Every build is checked against the retail executable: the project only counts code that reproduces the
original bytes exactly.

## Building

### Requirements

- Python 3.9+
- [Ninja](https://ninja-build.org/) 1.3+
- Windows, Linux or macOS (on non-Windows hosts the original compilers run through
  [wibo](https://github.com/decompals/wibo) or Wine; the build downloads what it needs)

### Steps

1. Clone the repository (the MusyX audio library is included under `extern/musyx`):

   ```
   git clone <this repository>
   ```

2. Extract `sys/main.dol` from your copy of the game (USA, `GXXE01`) and place it at
   `orig/GXXE01/sys/main.dol`. Any GameCube disc extraction tool (e.g. Dolphin's "Extract System Data")
   works.

3. Configure and build:

   ```
   python configure.py
   ninja
   ```

   A successful build ends with `build/GXXE01/main.dol: OK`, meaning the rebuilt executable is identical
   to the original.

## Repository layout

| Path | Contents |
|---|---|
| `src/` | Decompiled C/C++ source, organised like the original project |
| `include/` | Headers (game, Dolphin SDK, MSL, HAL sysdolphin) |
| `config/GXXE01/` | Symbol map, file splits and build configuration for the USA version |
| `configure.py` | Lists every source file and whether it currently matches |
| `tools/` | Build tooling |
| `extern/` | Third-party sources (MusyX audio library) |

Every file in `configure.py` is complete and linked into the build.

## What is certain and what is not

The rebuilt `main.dol` is identical to the retail one. That proves the instructions, not the original wording: different source can
compile to the same code. Most names come from symbol maps, some are guesses. In these places the source is only a plausible
reconstruction, because the exact code needed something with little or no other evidence:

| Function | What is inferred |
|---|---|
| `WS_GET_EXP` | the start values and the compiler setting around the function |
| `_peopleMoveRotate` | one calculation whose result is not used |
| `menuColosseumBattleConnectionMain` | one unused calculation and a lower optimisation level |
| `GSgfxVideoInit` | some `volatile` fields and two local variables |
| `SetVertexColorGradation` | the use of `__memcpy` |

The relocatable modules (REL) inside the disc archives are not part of this project yet.

## Contributing

Better evidence for the functions above, better names, and documentation are welcome. A change must keep
`ninja` finishing with `main.dol: OK`.

## About the original game

Pokémon XD: Gale of Darkness was developed by Genius Sonority and published by Nintendo and The Pokémon
Company (2005). Pokémon is a trademark of Nintendo, Creatures Inc. and GAME FREAK inc.

## Acknowledgements

Some engine functions shared with Pokémon Colosseum were adapted from the
[Pokémon Colosseum decompilation](https://github.com/dougchansan/pkmn-colosseum) (MIT; see
`THIRD_PARTY_LICENSES.txt`).

## Legal

This project is not affiliated with or endorsed by Nintendo, The Pokémon Company, Genius Sonority, Creatures
or GAME FREAK. It contains no game art, audio or disc files; menu graphics are
extracted from your own copy at build time. The source code is an independent reconstruction for
interoperability and preservation. Released under CC0 1.0 (see `LICENSE`); third-party license notices are
in `THIRD_PARTY_LICENSES.txt`.
