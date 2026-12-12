# LinkBoy

LinkBoy aims to run user-supplied Game Boy, Game Boy Color, and Game Boy Advance games locally in a web browser, with local saves and offline play. The first release focuses on single-player. Original link-cable multiplayer is a separate development goal.

## Project layout

This repository contains the LinkBoy application and its integration code. The sibling `../mgba/` directory is reserved for upstream mGBA source. mGBA is the initial emulator candidate, pending a successful browser prototype.

The workspace roadmap, development instructions, milestone tracker, and session log live one directory above this repository. LinkBoy's development documentation will live under `docs/`.

## Development

Use the `develop` branch for integration work. Start focused work on a `feature/*` or `experiment/*` branch. The `main` branch holds the reviewed baseline and will hold release-tested versions once the application is runnable.

Use ordinary Windows CMD or PowerShell for Git and frontend tooling, MSYS2 UCRT64 for native C/C++, and a dedicated Emscripten CMD session for WebAssembly builds.

See the [Windows development guide](docs/setup/windows-environment.md) for tool versions and setup checks.
