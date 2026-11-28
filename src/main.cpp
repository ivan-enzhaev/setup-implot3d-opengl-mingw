#include <iostream>
#include <glad/glad.h>
#include "imgui.h"
#include "imgui_impl_opengl3.h"
#include "implot3d.h"

int main()
{
    // Initialize Dear ImGui and ImPlot3D contexts
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImPlot3D::CreateContext();

    ImGuiIO &io = ImGui::GetIO();
    (void)io;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

    // Set display size and frame delta time for headless execution verification
    io.DisplaySize = ImVec2(380.0f, 380.0f);
    io.DeltaTime = 1.0f / 60.0f;

    // Build font atlas explicitly when renderer backend isn't creating textures
    unsigned char *pixels = nullptr;
    int width = 0;
    int height = 0;
    io.Fonts->GetTexDataAsRGBA32(&pixels, &width, &height);

    ImGui::StyleColorsDark();

    std::cout << "Dear ImGui version: " << IMGUI_VERSION << '\n';
    std::cout << "ImPlot3D version: " << IMPLOT3D_VERSION << '\n';
    std::cout << "ImPlot3D configured successfully!\n";

    // Sample 3D line data
    const float xs[4] = { 0.0f, 0.5f, 1.0f, 1.5f };
    const float ys[4] = { 0.0f, 1.0f, 0.5f, 1.5f };
    const float zs[4] = { 0.0f, 0.25f, 0.75f, 1.0f };

    // Simulate ImGui + ImPlot3D frame lifecycle
    ImGui::NewFrame();
    ImGui::Begin("ImPlot3D Test Window");
    if (ImPlot3D::BeginPlot("3D Line Plot"))
    {
        ImPlot3D::PlotLine("Sample Trajectory", xs, ys, zs, 4);
        ImPlot3D::EndPlot();
    }
    ImGui::End();
    ImGui::Render();

    // Cleanup contexts in reverse order of creation
    ImPlot3D::DestroyContext();
    ImGui::DestroyContext();

    return 0;
}
