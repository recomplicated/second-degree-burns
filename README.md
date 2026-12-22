# Second Degree Burns

A native PC build of the original Xbox **Burnout 2: Point of Impact** (USA,
Title ID 41430019), produced by statically recompiling the game's
`default.xbe` with [xboxrecomp](https://github.com/sp00nznet/xboxrecomp)
(with fixes, on [a fork](https://github.com/rtaranu/xboxrecomp)), drawing
with the toolkit's Vulkan renderer.

Status: playable in-game.

It shares its toolkit fork and tools with
[Third Degree Burns](https://github.com/rtaranu/third-degree-burns)
(Burnout 3), whose layout it follows.

An unofficial fan project, not affiliated with or endorsed by Electronic Arts
or Criterion Games. Burnout is a trademark of Electronic Arts Inc.

## No game data in this repository

This repository contains **only original code**. It contains no game
executables, assets, or recompiled code derived from them. Everyone builds from
their **own** disc. `.gitignore` excludes disc images, unpacked discs,
generated C, build output, saves and screenshots. Never force-add any of them.

## Building (Windows)

Requirements: Rust ([rustup](https://rustup.rs), with the Visual Studio C++
build tools it asks for), Python 3, Git for Windows (bash), and these next to
this folder (the compiler, CMake and Ninja are downloaded in step 3):

```
workspace/
  second-degree-burns/          this repo and its submodule
  xboxrecomp/                   the toolkit: branch integration of the fork
  deps/vulkan/include/          Vulkan-Headers (headers only)
  deps/imgui/                   Dear ImGui v1.93.0, for the renderer's menu (F1) and panel (F10)
  extracted/bo2/                your own unpacked disc (default.xbe and data)
```

```
git clone https://github.com/rtaranu/second-degree-burns
git -C second-degree-burns submodule update --init
git clone -b integration https://github.com/rtaranu/xboxrecomp xboxrecomp
git clone https://github.com/KhronosGroup/Vulkan-Headers deps/vulkan
git clone -b v1.93.0 https://github.com/ocornut/imgui deps/imgui
git -C xboxrecomp checkout $(cat second-degree-burns/TOOLKIT_COMMIT)
```

- One submodule, `common`:
  [xboxrecomp-common](https://github.com/rtaranu/xboxrecomp-common), the regen script,
  the CMake setup, the playbook and the debugging tools.
- `TOOLKIT_COMMIT` pins the toolkit commit; `regen.sh` refuses a different
  one and CMake warns. The last command above checks it out. After
  pulling this repository, run `git -C xboxrecomp fetch` and that command
  again.

Then:

1. Unpack your own disc image, from the `xboxrecomp` folder:
   `python -m tools.xiso unpack <your.iso> -o ../extracted/bo2`
2. Back in this folder, generate the C (Git Bash): `./regen.sh --disasm`.
   It runs Python as `py -3`; without the `py` launcher, set `PYTHON` to
   your `python.exe`.
3. Get the build tools, once: `python common/tools/build.py --get-tools`
   downloads llvm-mingw, CMake and Ninja, the versions the releases use, into
   `../deps`.
4. Build: `python common/tools/build.py`. The first build configures `build/`
   too.
5. Run: `bin\bo2.exe` (options: `--headless`, `--game-dir DIR` instead of
   `../extracted/bo2`, `--seconds N`)

Saves go to `saves\bo2`, an emulated Xbox hard disk. The game opens no console:
what it prints goes to `logs\bo2.log`, written afresh by each start, or to
wherever stderr is redirected.

The bring-up playbook is `common/docs/playbook/README.md`.

### Build times

Measured 2026-12-10 on 16 logical cores, `XR_OPTIMIZE_HUGE` off, toolkit
ee580359, after a toolkit move that changed the translator: every step of
`regen.sh` ran, and every generated file and the toolkit runtime were
recompiled. `regen.sh` was timed again on 2026-12-20 with `--disasm`, toolkit
159b8b19 (disassembler and translator in Rust). 35,949 functions, 1,749,569
lines of C in 36 files.

| Step | Time |
|---|---|
| `./regen.sh` | 27 s |
| `python common/tools/build.py`, everything (2026-12-22) | 1 min |

## License

GPL-3.0 (`LICENSE`).
