#pragma once

#include <functional>

void runGui(std::function<void()> func);
void ApplyStyle();
void CreateCenterWindow(const char* label, std::function<void()> func);