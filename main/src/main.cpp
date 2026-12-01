#include <imgui.h>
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

std::filesystem::path selected_dir;
std::filesystem::path loaded_dir;

struct Entry {
    std::string name;
    std::filesystem::path path;
    bool is_dir;
};

std::vector<Entry> cached_entries;
bool open_folder_pressed = false;

char input_folder_char[512] = "";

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
    ImGui::SetNextWindowFlags(ImGuiWindowFlags( ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoResize | 
                                                ImGuiWindowFlags_NoCollapse       | ImGuiWindowFlags_NoMove    ), true);
    ImGui::SetNextWindowPos(ImVec2(3.0f, 27.0f));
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
                            
                        }
                    }
                }
            }
            clipper.End();
        }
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
                                                ImGuiWindowFlags_NoCollapse       | ImGuiWindowFlags_NoMove    ), true);
    ImGui::SetNextWindowPos(ImVec2(362.0f, 27.0f));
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
                open_folder_pressed = false;
            }
        });
    }
    ImGui::End();
}

int main() {
    runGui([]() {
        mainGui();
    });
}   