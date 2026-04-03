# Plan: Port JQB_WindowsLib to CMake + MSVC

Port the library from PlatformIO/MinGW to a CMake build system targeting MSVC. Supports both static and shared (DLL) builds, with `add_subdirectory` and `find_package` consumer integration. PlatformIO files are preserved.

---

**Steps**

### Phase 1 — CMake Infrastructure

1. Create root `CMakeLists.txt` — project definition, C++17 requirement, `BUILD_SHARED_LIBS` option (default OFF), MSVC-only guard, `UNICODE`/`_UNICODE` defines, Windows version targeting (`_WIN32_WINNT=0x0601`), `/utf-8` flag, CRT linkage via `CMAKE_MSVC_RUNTIME_LIBRARY` (`/MT` for static, `/MD` for shared)
2. Create `cmake/JQBWindowsLibConfig.cmake.in` — template for `find_package` consumer support

### Phase 2 — Source Compatibility Edits (compiler-guarded, no MinGW breakage)

3. Modify `src/Core.h` — wrap `#define __weak __attribute__((weak))` in `#ifndef _MSC_VER`; on MSVC, define `__weak` as empty no-op
4. Modify `src/Core.cpp` — replace the 3 weak default functions with an `#ifdef _MSC_VER` block using `/alternatename` linker pragma (maps `init` → `jqb_default_init`, etc.), keeping GCC path in `#else`
5. Modify `src/UI/Chart/Chart.cpp` — define a portable `JQB_SNWPRINTF` macro at the top: `swprintf_s` on MSVC, `_snwprintf` on GCC. Replace 6 call sites (lines ~357–382)

### Phase 3 — DLL Export Support

6. Create `src/JQBExport.h` — defines `JQB_API` macro: `__declspec(dllexport)` when building the DLL, `__declspec(dllimport)` when consuming, empty for static builds. Controlled by `JQB_WINDOWSLIB_SHARED` + `JQB_WINDOWSLIB_EXPORTS` defines
7. Add `JQB_API` to ~25 public class declarations and free function declarations across all public headers (Core, all UI components, all IO modules, all Util classes). **Recommended shortcut:** start with CMake's `WINDOWS_EXPORT_ALL_SYMBOLS` target property for initial DLL support, then add explicit `JQB_API` markers as a follow-up

### Phase 4 — CMake Library Target

8. In root `CMakeLists.txt`, enumerate all source files (Core.cpp, 4 IO modules, 17 UI components, 4 Util modules = ~30 .cpp files). Create `add_library(JQBWindowsLib ${SOURCES})` — `BUILD_SHARED_LIBS` controls type
9. Link system libraries: `gdi32 comctl32 comdlg32 winmm ole32 shell32` via `target_link_libraries(PRIVATE ...)`. Dynamic DLLs (hid.dll, setupapi.dll, BluetoothApis.dll, etc.) need no link-time dependency
10. Set `target_include_directories(PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src> $<INSTALL_INTERFACE:include>)` — consumers get `#include <Core.h>` working directly

### Phase 5 — Install & Export (*depends on Phase 4*)

11. Add CMake install rules: `install(TARGETS ...)`, `install(DIRECTORY src/ DESTINATION include FILES_MATCHING PATTERN "*.h")`, `install(EXPORT JQBWindowsLibTargets ...)`
12. Wire up `configure_package_config_file()` + `write_basic_package_version_file()` using the `.cmake.in` template from step 2

### Phase 6 — Consumer Example (*parallel with Phase 5*)

13. Create `examples/cmake_hello/CMakeLists.txt` + `main.cpp` — minimal app that defines `setup()` / `loop()`, creates a `SimpleWindow` with a `Label`, links the library via `add_subdirectory`. Demonstrates the `wWinMain` entry point coming from the library.

---

**Relevant files**

| File | Status | Purpose |
|------|--------|---------|
| `CMakeLists.txt` | NEW | Root CMake build definition, library target, install rules |
| `cmake/JQBWindowsLibConfig.cmake.in` | NEW | `find_package` config template |
| `src/JQBExport.h` | NEW | DLL export/import macro |
| `src/Core.h` | MODIFY | `__weak` macro guard (line 52), `JQB_API` on `Core` class |
| `src/Core.cpp` | MODIFY | `/alternatename` pragma for MSVC weak symbol emulation |
| `src/UI/Chart/Chart.cpp` | MODIFY | `_snwprintf` → portable macro (6 call sites) |
| All `*.h` in `src/` | MODIFY | `JQB_API` on public classes (only if not using `WINDOWS_EXPORT_ALL_SYMBOLS`) |
| `examples/cmake_hello/CMakeLists.txt` | NEW | Consumer example build |
| `examples/cmake_hello/main.cpp` | NEW | Minimal app |

---

**Verification**

1. **Static build**: `cmake -B build -G "Visual Studio 17 2022"` then `cmake --build build --config Release` — zero errors, produces `.lib`
2. **Shared build**: `cmake -B build-shared -DBUILD_SHARED_LIBS=ON` then build — produces `.dll` + `.lib` import library
3. **add_subdirectory consumer**: Build `examples/cmake_hello` with `add_subdirectory(../../)` — links, runs, shows window
4. **find_package consumer**: `cmake --install build --prefix install`, then build a standalone project with `find_package(JQBWindowsLib REQUIRED)` — links and runs
5. **Weak symbol override**: Consumer defines `setup()` with a `MessageBoxW` → overrides library default, no linker error, message box appears
6. **PlatformIO preserved**: Confirm `library.json` and `compile_resources.py` are untouched; MinGW build still works

---

**Decisions**

- MSVC-only for CMake (no MinGW CMake path). Source edits are `#ifdef _MSC_VER` guarded — MinGW PlatformIO path unaffected
- `WINDOWS_EXPORT_ALL_SYMBOLS` recommended as initial DLL strategy; explicit `JQB_API` deferred
- `wWinMain` lives in the library (Core.cpp) — works for static builds. For DLL builds, it must be excluded from the DLL and provided separately (e.g., a `JQBWindowsLib::Main` object library or a header-only runner)
- C++ standard set to C++23 for modern features and MSVC support; can be dialed back to C++17 if needed
---

**Further Considerations**

1. **`wWinMain` in DLL builds**: The entry point cannot live inside a DLL. Recommend splitting Core.cpp into two parts: the `Core` class + helpers (go into DLL), and `wWinMain` + weak defaults (go into a separate `JQBWindowsLib_Main` static object library that consumers link). This adds a step but is architecturally correct.
2. **`WINDOWS_EXPORT_ALL_SYMBOLS` vs explicit `JQB_API`**: The former is quick but exports everything including internal symbols. If ABI stability matters long-term, investing in explicit `JQB_API` on ~25 classes is worth it. Can be done incrementally.
3. **CMake minimum version**: 3.20 is recommended (good MSVC support, `CMAKE_MSVC_RUNTIME_LIBRARY` works well). VS 2022 ships with CMake 3.21+.
