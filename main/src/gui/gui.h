#pragma once

#include <functional>

ImFont* droid_sans_mono;
void runGui(std::function<void()> func);
void ApplyStyle();
void CreateCenterWindow(const char* label, std::function<void()> func);