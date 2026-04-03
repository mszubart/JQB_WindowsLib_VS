// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 JAQUBA (https://github.com/JAQUBA)
// Part of JQB_WindowsLib — https://github.com/JAQUBA/JQB_WindowsLib

#include "Core.h"

Core::Core() {
	init();
}
Core _core;

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPWSTR lpCmdLine, int nCmdShow) {
    
    _core.hInstance = hInstance;
    _core.hPrevInstance = hPrevInstance;
    _core.lpCmdLine = lpCmdLine;
    _core.nCmdShow = nCmdShow;

    setup();
    MSG msg = {};
    while (true) {
        while (PeekMessageW(&msg, NULL, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                cleanup();
                return (int)msg.wParam;
            }
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
        loop();
        Sleep(1);
    }
    
    return (int)msg.wParam;
}

#ifdef _MSC_VER
/* MSVC weak-symbol emulation: if the application defines init/setup/loop,
   the linker picks those; otherwise it falls back to these defaults.       */
extern "C" void jqb_default_init(void)  {}
extern "C" void jqb_default_setup(void) {}
extern "C" void jqb_default_loop(void)  {}
extern "C" void jqb_default_cleanup(void) {}
#pragma comment(linker, "/alternatename:init=jqb_default_init")
#pragma comment(linker, "/alternatename:setup=jqb_default_setup")
#pragma comment(linker, "/alternatename:loop=jqb_default_loop")
#pragma comment(linker, "/alternatename:cleanup=jqb_default_cleanup")
#else
__weak void init() {}
__weak void setup() {}
__weak void loop() {}
__weak void cleanup() {}
#endif