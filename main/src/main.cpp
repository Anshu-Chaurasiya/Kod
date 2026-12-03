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
std::filesystem::path loaded_file;
std::filesystem::path selected_file;

struct Entry {
    std::string name;
    std::filesystem::path path;
    bool is_dir;
};

std::vector<Entry> cached_entries;
bool open_folder_pressed = false;

std::string file_data;
char input_folder_char[512] = "";

void ApplyStyle() {
    ImGuiStyle& style = ImGui::GetStyle();
    style.WindowRounding = 2.0f;
    style.ChildRounding = 2.0f;
    style.FrameRounding = 2.0f;
    style.GrabRounding = 2.0f;
    style.WindowBorderSize = 1.0f;
    style.FrameBorderSize = 1.0f;
    style.WindowPadding = ImVec2(10.0f, 10.0f);
    style.FramePadding = ImVec2(8.0f, 5.0f);
    style.ItemSpacing = ImVec2(8.0f, 5.0f);

    ImVec4* colors = style.Colors;
    colors[ImGuiCol_Text]                 = ImVec4(0.95f, 0.95f, 0.95f, 1.00f);
    colors[ImGuiCol_TextDisabled]         = ImVec4(0.50f, 0.50f, 0.50f, 1.00f);
    colors[ImGuiCol_WindowBg]             = ImVec4(0.06f, 0.06f, 0.06f, 1.00f);
    colors[ImGuiCol_ChildBg]              = ImVec4(0.08f, 0.08f, 0.08f, 1.00f);
    colors[ImGuiCol_PopupBg]              = ImVec4(0.08f, 0.08f, 0.08f, 1.00f);
    colors[ImGuiCol_Border]               = ImVec4(0.28f, 0.28f, 0.28f, 1.00f);
    colors[ImGuiCol_TitleBg]              = ImVec4(0.10f, 0.10f, 0.10f, 1.00f);
    colors[ImGuiCol_TitleBgActive]        = ImVec4(0.16f, 0.16f, 0.16f, 1.00f);
    colors[ImGuiCol_FrameBg]              = ImVec4(0.12f, 0.12f, 0.12f, 1.00f);
    colors[ImGuiCol_FrameBgHovered]       = ImVec4(0.18f, 0.18f, 0.18f, 1.00f);
    colors[ImGuiCol_FrameBgActive]        = ImVec4(0.24f, 0.24f, 0.24f, 1.00f);
    colors[ImGuiCol_Button]               = ImVec4(0.14f, 0.14f, 0.14f, 1.00f);
    colors[ImGuiCol_ButtonHovered]        = ImVec4(0.25f, 0.25f, 0.25f, 1.00f);
    colors[ImGuiCol_ButtonActive]         = ImVec4(0.85f, 0.85f, 0.85f, 1.00f);
    colors[ImGuiCol_Header]               = ImVec4(0.20f, 0.20f, 0.20f, 1.00f);
    colors[ImGuiCol_HeaderHovered]        = ImVec4(0.32f, 0.32f, 0.32f, 1.00f);
    colors[ImGuiCol_HeaderActive]         = ImVec4(0.85f, 0.85f, 0.85f, 1.00f);
    colors[ImGuiCol_Separator]            = ImVec4(0.28f, 0.28f, 0.28f, 1.00f);
    colors[ImGuiCol_TableHeaderBg]        = ImVec4(0.14f, 0.14f, 0.14f, 1.00f);
    colors[ImGuiCol_TableBorderStrong]    = ImVec4(0.28f, 0.28f, 0.28f, 1.00f);
    colors[ImGuiCol_TableBorderLight]     = ImVec4(0.18f, 0.18f, 0.18f, 1.00f);
    colors[ImGuiCol_TableRowBg]           = ImVec4(0.06f, 0.06f, 0.06f, 1.00f);
    colors[ImGuiCol_TableRowBgAlt]        = ImVec4(0.10f, 0.10f, 0.10f, 1.00f);
    colors[ImGuiCol_ScrollbarBg]          = ImVec4(0.06f, 0.06f, 0.06f, 1.00f);
    colors[ImGuiCol_ScrollbarGrab]        = ImVec4(0.25f, 0.25f, 0.25f, 1.00f);
    colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.40f, 0.40f, 0.40f, 1.00f);
    colors[ImGuiCol_ScrollbarGrabActive]  = ImVec4(0.75f, 0.75f, 0.75f, 1.00f);
}

void CreateCenterWindow(const char* label, std::function<void()> func) {
    ImGuiWindowFlags flags = ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse;
    ImGuiViewport* viewport = ImGui::GetMainViewport();
    ImVec2 center = ImVec2(
        viewport->Pos.x + viewport->Size.x * 0.5f,
        viewport->Pos.y + viewport->Size.y * 0.5f
    );

    ImGui::SetNextWindowPos(center, ImGuiCond_Always, ImVec2(0.5f, 0.5f));
    ImGui::SetNextWindowSize(ImVec2(500.0f, 300.0f), ImGuiCond_Appearing);

    ImGui::Begin(label, nullptr, flags);
    func();
    ImGui::End();
}

void mainGui() {
    bool styled = false;
    if (!styled) {
        ApplyStyle();
    }
    ImGui::SetNextWindowFlags(ImGuiWindowFlags( ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoResize | 
                                                ImGuiWindowFlags_NoCollapse       | ImGuiWindowFlags_NoMove    ), true);
    ImGui::SetNextWindowPos(ImVec2(3.0f, 32.0f));
    ImGui::SetNextWindowSize(ImVec2(355.0f, 970.0f));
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
                        }
                        else {
                            selected_file = entry.path;
                        }
                    }
                }
            }
            clipper.End();
        }
    }
    else {  
    }
    ImGui::End();
    
    ImGui::SetNextWindowFlags(ImGuiWindowFlags( ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoResize | 
                                                ImGuiWindowFlags_NoCollapse       | ImGuiWindowFlags_NoMove   |
                                                ImGuiWindowFlags_MenuBar          | ImGuiWindowFlags_NoTitleBar ), true);
    ImGui::SetNextWindowPos(ImVec2(4.0f, 5.0f));
    ImGui::SetNextWindowSize(ImVec2(1912.0f, 1.0f));
    ImGui::Begin("Tab");
    ImGui::BeginMenuBar();
    if (ImGui::BeginMenu("File")) {
        ImGui::EndMenu();
    }
    ImGui::EndMenuBar();
    ImGui::End();
    
    ImGui::SetNextWindowFlags(ImGuiWindowFlags( ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoResize | 
                                                ImGuiWindowFlags_NoCollapse       | ImGuiWindowFlags_NoMove   |
                                                ImGuiWindowFlags_NoScrollbar ), true);
    ImGui::SetNextWindowPos(ImVec2(362.0f, 32.0f));
    ImGui::SetNextWindowSize(ImVec2(1555.0f, 970.0f));
    ImGui::Begin("Main");
    if (selected_dir.empty()) {
        if (ImGui::Button("Open Folder")) {
            open_folder_pressed = true;
        }
    }

    if (open_folder_pressed) {
        CreateCenterWindow("Select Folder", []() {
            ImGui::InputText("##Input", input_folder_char, IM_COUNTOF(input_folder_char));
            if (ImGui::Button("Done")) {
                selected_dir = input_folder_char;
                main_folder_path = selected_dir;
                open_folder_pressed = false;
            }
        });
    }

    if (!selected_file.empty()) {
        if (selected_file != loaded_file) {
            std::ifstream file(selected_file);

            if (!file.is_open()) {
                std::cout << "File could not be accessed!" << std::endl;
            }

            std::string line;
            file_data = "";
            while (std::getline(file, line)) {
                file_data += line + '\n';
            }
        }
    }

    if (!selected_file.empty()) {
        std::ofstream file(selected_file);

        if (!file.is_open()) {
            std::cout << "File Could not be accessed!" << std::endl;
        }
        else {
            ImGui::InputTextMultiline("##Nothing", &file_data, ImVec2(1535.0f, 925.0f), ImGuiInputTextFlags_AllowTabInput);
            file << file_data;
            file.close();
        }
    }
    ImGui::End();
}

int main() {
    runGui([]() {
        mainGui();
    });
}   
