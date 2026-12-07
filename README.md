# Mombo Combo Legacy — Xbox 360 starter (720p)

**Status:** Milestone 001 / technical boot prototype. This is NOT a complete port of Mombo Combo Legacy.

This repository contains an original Xbox 360 homebrew starter built around the public
[xsdk](https://github.com/xenosworks/xsdk) project. It opens a 1280×720 display, reads
the controller, changes the background colour with the left stick/triggers, logs startup
and exits with Back. It deliberately contains no original game code, levels, characters,
textures, music, or other proprietary assets.

Only add game source code and assets that you created or are authorized to use.

## Target

- Console: Xbox 360 RGH/JTAG
- SDK: `xenosworks/xsdk` (not Microsoft's proprietary XDK)
- Output: `.xex`
- Display mode: 720p (1280×720)
- Input: Xbox 360 controller

## Build in GitHub Codespaces (Linux)

The current xsdk getting-started guide requires a Linux environment, about 10 GB free,
CMake 3.25+, Python 3.11+, and a GCC 15.3-based PowerPC toolchain. A phone can open
Codespaces in the browser, but the build itself runs in its Linux container.

Run these commands in the Codespaces terminal:

```bash
sudo apt update
sudo apt install -y build-essential bison flex texinfo libgmp-dev libmpfr-dev libmpc-dev \
  curl xz-utils patch python3 cmake ninja-build git

# Antes de clonar o SDK, anote o caminho do seu projeto:
PROJECT_DIR="$PWD"

git clone https://github.com/xenosworks/xsdk.git ~/xsdk
cd ~/xsdk
PREFIX="$HOME/xsdk-gcc" WORK="$HOME/xsdk-gcc-work" JOBS="$(nproc)" tools/toolchain/build.sh
make -j"$(nproc)"

cd "$PROJECT_DIR"
cmake -S . -B build -G Ninja \
  -DCMAKE_TOOLCHAIN_FILE="$HOME/xsdk/cmake/xsdk.cmake" \
  -DXSDK_TOOLCHAIN="$HOME/xsdk-gcc" \
  -DCMAKE_BUILD_TYPE=RelWithDebInfo
cmake --build build
```

If the `cd` back to the project fails, use `pwd` before cloning xsdk and return to
that project directory manually. The expected output is:

```text
build/mombo_combo_legacy.xex
```

The first toolchain build may take a while and needs substantial free disk space.
Follow the upstream xsdk guide if a dependency or toolchain step differs:
https://github.com/xenosworks/xsdk/blob/main/docs/GETTING_STARTED.md

## Test on the console

1. Confirm the console is RGH/JTAG and Aurora (or another dashboard) can launch homebrew XEX files.
2. Copy `build/mombo_combo_legacy.xex` to a folder on the console using your normal file-transfer method.
3. Launch the XEX from the dashboard.
4. The display should open in 720p. Move the left stick / triggers to change the background.
5. Press **Back** to return to the dashboard.
6. Retrieve `mombo_combo_legacy.log` from the same folder as the XEX.

The SDK guide documents the log file and XEX deployment:
https://github.com/xenosworks/xsdk/blob/main/docs/GETTING_STARTED.md

## What this milestone does not implement

- No Mombo Combo Legacy gameplay or original game assets.
- No level loader, collisions, animation system, enemies, bosses, audio, save system, or menus.
- No promise that a full game port is possible from a packaged game build alone.
- No XEX is included in this ZIP: the XEX must be built using xsdk's toolchain.

## Send back errors

Send the complete terminal error (copy the text, not just a screenshot if possible) and,
after testing on the console, the complete `mombo_combo_legacy.log`. Include whether the
failure happened during dependency installation, toolchain build, CMake configure, compile,
or console launch. Remove any network passwords before sharing logs.

## Upstream references

- xsdk source and licence: https://github.com/xenosworks/xsdk
- xsdk getting started: https://github.com/xenosworks/xsdk/blob/main/docs/GETTING_STARTED.md
- xsdk template: https://github.com/xenosworks/xsdk/tree/main/samples/template
