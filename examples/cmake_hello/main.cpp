// Minimal JQB_WindowsLib example — CMake + MSVC
#include <Core.h>
#include <UI/SimpleWindow/SimpleWindow.h>
#include <UI/Label/Label.h>
#include <UI/Button/Button.h>

SimpleWindow* window;

void setup() {
    window = new SimpleWindow(400, 300, "Hello JQB (CMake)", 0);
    window->init();
    window->setBackgroundColor(RGB(30, 30, 38));

    auto* lbl = new Label(20, 20, 360, 30, L"Hello from CMake + MSVC!");
    window->add(lbl);
    lbl->setTextColor(RGB(0, 220, 80));

    window->add(new Button(20, 70, 150, 35, "Click Me", [](Button*) {
        MessageBoxW(NULL, L"It works!", L"JQBWindowsLib", MB_OK);
    }));
}

void loop() {}
