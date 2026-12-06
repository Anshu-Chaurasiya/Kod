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
    };
    saveData(data);
}

void fetchDataM() {
    std::vector<std::string> data = fetchData();
    selected_dir = data[0];
    selected_file = data[1];
    main_folder_path = data[2];
}

void fileViewer() {
    ImGui::SetNextWindowFlags(ImGuiWindowFlags( ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoResize | 
                                                ImGuiWindowFlags_NoCollapse       | ImGuiWindowFlags_NoMove   |
                                                ImGuiWindowFlags_NoScrollbar ), true);
    ImGui::SetNextWindowPos(ImVec2(3.0f, 70.0f));
    ImGui::SetNextWindowSize(ImVec2(355.0f, 930.0f));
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
    ImGui::SetNextWindowSize(ImVec2(1912.0f, 62.0f));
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
            selected_dir = "";
            main_folder_path = "";
        }
        if (ImGui::MenuItem("Close File")) {
            selected_file = "";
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
    ImGui::SetNextWindowPos(ImVec2(362.0f, 70.0f));
    ImGui::SetNextWindowSize(ImVec2(1555.0f, 930.0f));
    ImGui::Begin("Main");
    if (selected_dir.empty() && selected_file.empty()) {
        if (ImGui::Button("Open Folder")) {
            open_folder_pressed = true;
        }
        if (ImGui::Button("Open File")) {
            open_file_pressed = true;
        }
    }

    if (open_folder_pressed || open_file_pressed) {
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
        std::ifstream file(selected_file);

        if (!file.is_open()) {
            std::cout << "File could not be accessed!" << std::endl;
        }

        std::string line;
        file_data = "";
        while (std::getline(file, line)) {
            file_data += line + '\n';
        }
        ImGuiInputTextFlags input_flags = ImGuiInputTextFlags_AllowTabInput;
        ImGui::InputTextMultiline("##Nothing", &file_data, ImVec2(1535.0f, 890.0f), input_flags);
        {
            std::ofstream file(selected_file);

            if (!file.is_open()) {
                std::cout << "File could not be accessed!" << std::endl;
            }
            else {
                file << file_data;
            }
        }
    }
    ImGui::End();
}

void mainGui() {
    static bool styled = false;
    if (!styled) { ApplyStyle(); }
    fileViewer();
    tab();
    mainWindow();
}

int main() {
    fetchDataM();
    runGui(mainGui);
}   