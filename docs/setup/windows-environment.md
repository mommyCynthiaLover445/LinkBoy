# Windows development setup

This guide records the verified Milestone 0 environment. The versions below describe the baseline used for the initial checks.

| Environment | Verified tools |
|---|---|
| Native Windows, build 19045.6466 | Git 2.42.0.windows.2, Node.js 26.13.1, npm 11.20.0, Python 3.11.2 |
| MSYS2 UCRT64 | GCC and G++ 16.2.0 Rev7, CMake 4.5.1, Ninja 1.13.2, GDB 18.1, Python 3.14.10 |
| Emscripten Windows CMD | Emscripten 7.0.5, commit `8a4769663e53a3b44b1da03809cb079b45e032a4` |

## Choose a terminal

- Use ordinary Windows CMD or PowerShell for Git and frontend tooling. npm was verified in CMD.
- Use the **MSYS2 UCRT64** Start menu entry for native C/C++. In that shell, `echo "$MSYSTEM"` should print `UCRT64`, and `command -v gcc g++ cmake ninja` should show paths under `/ucrt64/bin`. Keep UCRT64 libraries and build outputs separate from MINGW64.
- Open `emcmdprompt.bat` from the installed SDK for WebAssembly work. In an existing CMD window, you can also load the environment with `call "C:\path\to\emsdk\emsdk_env.bat"` using your actual SDK path. This applies for the life of the window. Keep separate CMake build directories for native and WebAssembly builds.

## Emscripten

Follow the [official emsdk installation guide](https://emscripten.org/docs/getting_started/downloads.html) for Windows. In the extracted SDK folder, run `emsdk.bat install 7.0.5` and then `emsdk.bat activate 7.0.5` to reproduce the baseline.

In an Emscripten CMD window, check the compiler and executable paths.

```cmd
emcc --version
where.exe emcc emcmake node python cmake ninja
```

In the verified session, `emcc` and `emcmake` resolved inside the SDK. The SDK configured its bundled Node 24.19.0 and Python 3.13.3 through `EMSDK_NODE` and `EMSDK_PYTHON`. Bare `node` and `python` resolved to the regular Windows installations first. CMake and Ninja resolved to the UCRT64 installations. Their compatibility with the mGBA build remains to be tested.

For a smoke test, use a new scratch folder outside the repository. Run one command at a time and stop if a step fails.

```cmd
echo int main(void) { return 0; }> smoke.c
emcc smoke.c -o smoke.js
dir smoke.wasm
node smoke.js && echo Smoke test passed
```

The Milestone 0 test produced a 1,089-byte WebAssembly file and printed `Smoke test passed`. A second Windows CMD session successfully loaded the installed SDK.

## Repository checks

Run `git status --short --branch` inside `LinkBoy/` to see the current branch and any uncommitted changes. Run `git branch --list` to list local branches. The initial setup uses `main` and `develop`, with upstream mGBA reserved in the separate sibling folder `../mgba/`.
