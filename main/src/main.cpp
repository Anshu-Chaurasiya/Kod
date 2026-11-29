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

void mainGui() {
    ImGui::SetNextWindowFlags(ImGuiWindowFlags( ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoResize | 
                                                ImGuiWindowFlags_NoCollapse       | ImGuiWindowFlags_NoMove    ), true);
    ImGui::SetNextWindowPos(ImVec2(3.0f, 27.0f));
    ImGui::SetNextWindowSize(ImVec2(355.0f, 970.0f));
    ImGui::Begin("Files Viewer");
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
    if (ImGui::BeginMenu("Edit")) {
        ImGui::EndMenu();
    }
    ImGui::EndMenuBar();
    ImGui::End();
    
    ImGui::SetNextWindowFlags(ImGuiWindowFlags( ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoResize | 
                                                ImGuiWindowFlags_NoCollapse       | ImGuiWindowFlags_NoMove    ), true);
    ImGui::SetNextWindowPos(ImVec2(362.0f, 27.0f));
    ImGui::SetNextWindowSize(ImVec2(1555.0f, 970.0f));
    ImGui::Begin("Main");
    ImGui::End();
}

int main() {
    runGui( [=] () {
        mainGui();
    });
}