# M1 mGBA WebAssembly build

On 2026-12-26, the single-threaded library linked into a WebAssembly module and both emulator cores initialized in Node.js.

## Inputs and tools

- [Selected mGBA source and revision](../../emulator/UPSTREAM.md) including bundled inih. The build uses LinkBoy/emulator/mgba.
- [Windows setup](../setup/windows-environment.md) with Emscripten 7.0.5, SDK Python, UCRT64 CMake and Ninja. The probe ran with SDK Node.js 24.19.0.
- Library-only mode builds the GB/GBC and GBA cores. Qt, SDL, FFmpeg and external compression libraries were unnecessary for this test.

## Configuration and evidence

From LinkBoy in an activated Emscripten CMD, the combined settings for the successful build are

```cmd
emcmake cmake -S emulator/mgba -B emulator/build/mgba-wasm-m1-single -G Ninja -DLIBMGBA_ONLY=ON -DM_CORE_GB=ON -DM_CORE_GBA=ON -DSKIP_GIT=ON -DHAVE_PTHREAD_H=OFF -DCMAKE_C_FLAGS:STRING=-D_GNU_SOURCE -DCMAKE_BUILD_TYPE=Release -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
cmake --build emulator/build/mgba-wasm-m1-single --target mgba --parallel 4
```

The actual run added _GNU_SOURCE to the existing cache after strict C11 hid PATH_MAX, strdup and strlcpy. All 131 commands included the flag. Preprocessing thread.c confirmed DISABLE_THREADING. The archive contained 131 objects and occupied 1,412,390 bytes.

The [test](../../emulator/wrapper/tests/link-test.c) used the generated src/core/core.c compiler options from compile_commands.json with the input and object paths changed. From the build directory, the link and run steps were equivalent to

```cmd
emcc link-test/link-test.o libmgba.a -sENVIRONMENT=node -sEXIT_RUNTIME=1 -o link-test/link-test.js
node link-test/link-test.js
```

The module occupied 825,805 bytes. Each core was created, initialized, checked for the expected platform and released. Node exited 0. The initial sandbox run was denied loader access before the probe started. The successful run used workspace access.

Warnings included signedness, fixed-width game IDs and a save-data log format mismatch. Browser loading and ROM gameplay are M2 checks. The tested loader targets Node.js.
