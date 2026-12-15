#pragma once
#include <functional>
#include <imgui.h>

extern ImFont* droid_sans_mono;
extern ImFont* jetbrains_mono;
extern ImFont* cascadia_code;
extern ImFont* victor_mono;
extern bool load_victor_mono;
extern bool load_cascadia;
extern bool load_jetbrains;
extern bool load_droid_sans;

void runGui(std::function<void()> func);
void ApplyStyle();
void CreateCenterWindow(const char* label, std::function<void()> func);
