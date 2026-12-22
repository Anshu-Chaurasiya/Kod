#include <imgui.h>
#include <imgui_stdlib.h>
#include <imconfig.h> 
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>
#include <imgui_internal.h>
#include <imstb_rectpack.h>
#include <imstb_textedit.h>
#include <imstb_truetype.h>

#include <gui.h>
#include <saves.h> 
#include <sh.h>

#include <iostream>
#include <string>
#include <format>
#include <fstream>
#include <filesystem>
#include <vector>
#include <unordered_map>
#include <functional>

std::filesystem::path main_folder_path;
std::filesystem::path selected_dir;
std::filesystem::path loaded_dir;
std::filesystem::path selected_file;
std::filesystem::path loaded_file;

std::string current_palette = "dark";
std::string current_font = "default";

struct Entry {
    std::string name;
    std::filesystem::path path;
    bool is_dir;
};

std::vector<Entry> cached_entries;
bool open_folder_pressed = false;
bool open_file_pressed = false;

std::string file_data;
char input_folder_char[512] = "";

void saveDataM() {
    std::vector<std::string> data = {
        selected_dir.string(),
        selected_file.string(),
        main_folder_path.string(),
        current_palette,
        current_font,
    };
    saveData(data);
}

void fetchDataM() {
    std::vector<std::string> data = fetchData();
    if (data.size() >= 1) { selected_dir = data[0]; }
    if (data.size() >= 2) { selected_file = data[1]; }
    if (data.size() >= 3) { main_folder_path = data[2]; }
    if (data.size() >= 4) { current_palette = data[3]; }
    if (data.size() >= 5) { 
        current_font = data[4]; 
        if (current_font == "droid_sans_mono") { load_droid_sans = true; }
        if (current_font == "jetbrains_mono")  { load_jetbrains = true; }
    }
}

bool pushFont(const std::string& font) {
    if (font == "droid_sans_mono" && droid_sans_mono != nullptr) {
        ImGui::PushFont(droid_sans_mono);
        return true;
    }
    if (font == "jetbrains_mono" && jetbrains_mono != nullptr) {
        ImGui::PushFont(jetbrains_mono);
        return true;
    }
    if (font == "cascadia_code" && cascadia_code != nullptr) {
        ImGui::PushFont(cascadia_code);
        return true;
    }
    if (font == "victor_mono" && victor_mono != nullptr) {
    	ImGui::PushFont(victor_mono);
    	return true;
    }
    return false;
}

void fileViewer() {
    ImGui::SetNextWindowFlags(ImGuiWindowFlags( ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoResize | 
                                                ImGuiWindowFlags_NoCollapse       | ImGuiWindowFlags_NoMove   |
                                                ImGuiWindowFlags_NoScrollbar ), true);
    ImGui::SetNextWindowPos(ImVec2(3.0f, 90.0f));
    ImGui::SetNextWindowSize(ImVec2(355.0f, 912.0f));
    ImGui::Begin("Files Viewer");
    if (!selected_dir.empty()) {
        if (selected_dir != loaded_dir) {
            cached_entries.clear();

            for (const auto& entry : std::filesystem::directory_iterator(selected_dir)) {
                cached_entries.push_back({
                    entry.path().filename().string(),
                    entry.path(),
                    entry.is_directory()
                });
            }
            loaded_dir = selected_dir;
        }

        if (cached_entries.empty()) { 
        ImGui::Text("No files or directories found.");
        } 
        else {
            ImGuiListClipper clipper;
            clipper.Begin(static_cast<int>(cached_entries.size()));

            while (clipper.Step()) {
                for (int i = clipper.DisplayStart; i < clipper.DisplayEnd; i++) {
                    const auto& entry = cached_entries[i];
                    if (ImGui::Button(entry.name.c_str())) {
                        if (entry.is_dir) {
                            selected_dir = entry.path;
                            saveDataM();
                        }
                        else {
                            selected_file = entry.path;
                            saveDataM();
                        }
                        
                    }
                }
            }
            clipper.End();
        }
    }
    ImGui::End();
}

void tab() {
    ImGui::SetNextWindowFlags(ImGuiWindowFlags( ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoResize | 
                                                ImGuiWindowFlags_NoCollapse       | ImGuiWindowFlags_NoMove   |
                                                ImGuiWindowFlags_MenuBar          | ImGuiWindowFlags_NoTitleBar|
                                                ImGuiWindowFlags_NoScrollbar      | ImGuiWindowFlags_NoScrollWithMouse), true);
    ImGui::SetNextWindowPos(ImVec2(4.0f, 5.0f));
    ImGui::SetNextWindowSize(ImVec2(1912.0f, 80.0f));
    ImGui::Begin("Tab");
    ImGui::BeginMenuBar();
    if (ImGui::BeginMenu("File")) {
        if (ImGui::MenuItem("Open Folder")) {
            open_folder_pressed = true;
        }
        if (ImGui::MenuItem("Open File")) {
            open_file_pressed = true;
        }
        if (ImGui::MenuItem("Close Folder")) {
            selected_dir.clear();
            main_folder_path.clear();
        }
        if (ImGui::MenuItem("Close File")) {
            selected_file.clear();
            loaded_file.clear();
        }
        if (ImGui::BeginMenu("Change Palette")) {
            if (ImGui::MenuItem("Dark Palette")) {
                current_palette = "dark";
                changePalette(current_palette);
            }
            if (ImGui::MenuItem("Light Palette")) {
                current_palette = "light";
                changePalette(current_palette);
            }
            if (ImGui::MenuItem("Retro Blue Palette")) {
                current_palette = "retroblue";
                changePalette(current_palette);
            }
            ImGui::EndMenu();
        }
        if (ImGui::BeginMenu("Change Font")) {
            if (ImGui::MenuItem("Droid Sans Mono")) {
                current_font = "droid_sans_mono";
                if (droid_sans_mono == nullptr) { load_droid_sans = true; }
                saveDataM();
            }
            if (ImGui::MenuItem("JetBrains Mono")) {
                current_font = "jetbrains_mono";
                if (jetbrains_mono == nullptr) { load_jetbrains = true; }
                saveDataM();
            }
            if (ImGui::MenuItem("Cascadia Code")) {
                current_font = "cascadia_code";
                if (cascadia_code == nullptr) { load_cascadia = true; }
                saveDataM();
            }
            if (ImGui::MenuItem("Victor Mono")) {
            	current_font = "victor_mono";
            	if (victor_mono == nullptr) { load_victor_mono = true; }
            	saveDataM();
            }
            if (ImGui::MenuItem("Default")) {
                current_font = "default";
                saveDataM();
            }
            ImGui::EndMenu();
        }
        ImGui::EndMenu();
    }
    ImGui::EndMenuBar();
    if (ImGui::Button("Back")) {
        std::filesystem::path norm_current = selected_dir.lexically_normal();
        std::filesystem::path norm_root = main_folder_path.lexically_normal();
        if (!norm_current.empty() && norm_current != norm_root && norm_current.has_parent_path()) {
            selected_dir = norm_current.parent_path();
            saveDataM();
        }
    }
    ImGui::End();
}

void mainWindow() {
    ImGui::SetNextWindowFlags(ImGuiWindowFlags( ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoResize | 
                                                ImGuiWindowFlags_NoCollapse       | ImGuiWindowFlags_NoMove   |
                                                ImGuiWindowFlags_NoScrollbar      | ImGuiWindowFlags_NoScrollWithMouse), true);
    ImGui::SetNextWindowPos(ImVec2(362.0f, 90.0f));
    ImGui::SetNextWindowSize(ImVec2(1555.0f, 912.0f));
    ImGui::Begin("Main");
    if (selected_dir.empty() && selected_file.empty()) {
        if (ImGui::Button("Open Folder")) {
            open_folder_pressed = true;
        }
        if (ImGui::Button("Open File")) {
            open_file_pressed = true;
        }
    }

    if (open_folder_pressed || open_file_pressed ) {
        std::string title;
        if (open_folder_pressed) {
            title = "Open Folder";
        }
        if (open_file_pressed) {
            title = "Open File";
        }
        CreateCenterWindow(title.c_str(), []() {
            ImGui::InputText("##Input", input_folder_char, IM_COUNTOF(input_folder_char));
            if (ImGui::Button("Done")) {
                if (open_folder_pressed) {
                    selected_dir = input_folder_char;
                    main_folder_path = selected_dir;
                    open_folder_pressed = false;
                }
                if (open_file_pressed) {
                    selected_file = input_folder_char;
                    open_file_pressed = false;
                }
                saveDataM();
                input_folder_char[0] = '\0';
            }
        });
    }
    
    if (!selected_file.empty()) {
        if (ImGui::IsKeyDown(ImGuiKey_LeftCtrl) || ImGui::IsKeyDown(ImGuiKey_RightCtrl)) {
            if (ImGui::IsKeyPressed(ImGuiKey_Z)) {
                editor.Undo();
            }
            if (ImGui::IsKeyPressed(ImGuiKey_Y)) {
                editor.Redo();
            } 
            if (ImGui::IsKeyPressed(ImGuiKey_X)) {
                editor.Cut();
            }
            if (ImGui::IsKeyPressed(ImGuiKey_A)) {
                editor.SelectAll();
            }
        }
        if (selected_file != loaded_file) {
            loaded_file = selected_file; 
            std::ifstream in(selected_file);
            if (!in.is_open()) {
                std::cout << "File could not be accessed!" << std::endl;
            }
            else {
                std::ostringstream ss;
                ss << in.rdbuf();
                file_data = ss.str();

                initSyntaxHighlight(selected_file.extension().string(), current_palette);
                editor.SetText(file_data);
                loaded_file = selected_file;
            }
        }
        editor.Render("##Nothing", ImVec2(1535.0f, 865.0f), true);
        UpdateAutoComplete(editor, selected_file);
        if (editor.IsTextChanged()) {
            static int last_len = 0;
            std::string text = editor.GetText();
            auto pos = editor.GetCursorPosition();

            if ((int)text.size() > last_len && pos.mColumn > 0) {
                auto lines = editor.GetTextLines();
                if (lines[pos.mLine][pos.mColumn - 1] == '{') {
                    editor.InsertText("}");
                    editor.SetCursorPosition(pos);
                    text = editor.GetText();
                }
            }
            last_len = (int)text.size();
            file_data = editor.GetText();
            std::ofstream out(selected_file);
            if (!out.is_open()) {
                std::cout << "File could not be accessed!" << std::endl;
            }
            else {
                out << file_data;
            }
        }
    }
    ImGui::End();
}

void mainGui() {
    static bool styled = false;
    if (!styled) { ApplyStyle(); styled = true; }
    bool font_pushed = pushFont(current_font);
    fileViewer();
    tab();
    mainWindow();
    if (font_pushed) { ImGui::PopFont(); }
}

int main() {
    fetchDataM();
    runGui(mainGui); 
}   








