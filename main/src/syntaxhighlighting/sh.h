#pragma once
#include <string>
#include <TextEditor.h>

extern TextEditor editor;
void changeLanguageDefinition(const std::string language_extension);
void changePalette(const std::string palette);
void initSyntaxHighlight(const std::string &language_extension, const std::string palette);