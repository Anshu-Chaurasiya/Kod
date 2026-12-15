#include <string>
#include <imgui.h>
#include <TextEditor.h>

TextEditor editor;

void changeLanguageDefinition(const std::string language_extension) {
    if (language_extension == ".cpp" || language_extension == ".hpp" || language_extension == ".cc"  || language_extension == ".cxx" || language_extension == ".h") {
        editor.SetLanguageDefinition(TextEditor::LanguageDefinition::CPlusPlus());
    }
    else if (language_extension == ".c") {
        editor.SetLanguageDefinition(TextEditor::LanguageDefinition::C());
    }
    else if (language_extension == ".glsl" || language_extension == ".vert" || language_extension == ".frag") {
        editor.SetLanguageDefinition(TextEditor::LanguageDefinition::GLSL());
    }
    else if (language_extension == ".lua") {
        editor.SetLanguageDefinition(TextEditor::LanguageDefinition::Lua());
    }
    else if (language_extension == ".sql") {
        editor.SetLanguageDefinition(TextEditor::LanguageDefinition::SQL());
    }
    else {
        editor.SetLanguageDefinition(TextEditor::LanguageDefinition{});
    }
}

void changePalette(const std::string palette) {
    if (palette == "dark") {
        editor.SetPalette(TextEditor::GetDarkPalette());
    }
    else if (palette == "retroblue") {
        editor.SetPalette(TextEditor::GetRetroBluePalette());
    }
    else if (palette == "light") {
        editor.SetPalette(TextEditor::GetLightPalette());
    }
}

void initSyntaxHighlight(const std::string &language_extension, const std::string palette) {
    changeLanguageDefinition(language_extension);
    changePalette(palette);
}
