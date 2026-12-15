// standalone_vr_imgui.cpp
// Pure OpenXR standalone VR only. Orange theme + kitty shape background.
// Logs to /Android/data/com.random.game/files/log/
#include "imgui.h"
#include "imgui_impl_vulkan.h"
#include "imgui_impl_opengl3.h"
#include <openxr/openxr.h>
#include <openxr/openxr_platform.h>
#include <vulkan/vulkan.h>
#include <GLES3/gl3.h>
#include <fstream>
#include <string>
#include <filesystem>

std::string g_package = "com.random.game";
std::ofstream g_log;
XrInstance g_instance = XR_NULL_HANDLE;
XrSession g_session = XR_NULL_HANDLE;
XrSpace g_localSpace = XR_NULL_HANDLE;
VkInstance g_vkInstance = VK_NULL_HANDLE;
VkDevice g_vkDevice = VK_NULL_HANDLE;
VkQueue g_vkQueue = VK_NULL_HANDLE;
bool g_useVulkan = false;
float speed = 5.f;

void InitLog()
{
    std::string path = "/storage/emulated/0/Android/data/" + g_package + "/files/log/vr_imgui_log.txt";
    std::filesystem::create_directories(std::filesystem::path(path).parent_path());
    g_log.open(path, std::ios::app);
    g_log << "[Standalone VR ImGui] Started\n";
    g_log.flush();
}

void Log(const std::string& m)
{
    if (g_log.is_open()) { g_log << m << "\n"; g_log.flush(); }
}

void SetupOrangeKittyStyle()
{
    ImGuiStyle& style = ImGui::GetStyle();
    style.Colors[ImGuiCol_WindowBg] = ImVec4(1.0f, 0.5f, 0.0f, 0.85f); // orange
    style.Colors[ImGuiCol_TitleBg] = ImVec4(1.0f, 0.4f, 0.0f, 1.0f);
    style.Colors[ImGuiCol_TitleBgActive] = ImVec4(1.0f, 0.6f, 0.1f, 1.0f);
    style.Colors[ImGuiCol_Button] = ImVec4(1.0f, 0.55f, 0.0f, 1.0f);
    style.Colors[ImGuiCol_ButtonHovered] = ImVec4(1.0f, 0.7f, 0.2f, 1.0f);
    style.Colors[ImGuiCol_FrameBg] = ImVec4(0.9f, 0.45f, 0.0f, 0.7f);
    style.WindowRounding = 8.f;
    style.FrameRounding = 6.f;
}

void DrawKittyBackground()
{
    ImDrawList* draw = ImGui::GetBackgroundDrawList();
    ImVec2 center = ImGui::GetMainViewport()->GetCenter();
    // simple kitty silhouette behind everything
    draw->AddCircleFilled(ImVec2(center.x - 40, center.y - 80), 35, IM_COL32(255, 140, 0, 180)); // head
    draw->AddTriangleFilled(ImVec2(center.x - 70, center.y - 100), ImVec2(center.x - 50, center.y - 130), ImVec2(center.x - 30, center.y - 100), IM_COL32(255, 140, 0, 180)); // left ear
    draw->AddTriangleFilled(ImVec2(center.x - 10, center.y - 100), ImVec2(center.x + 10, center.y - 130), ImVec2(center.x + 30, center.y - 100), IM_COL32(255, 140, 0, 180)); // right ear
    draw->AddCircleFilled(ImVec2(center.x - 50, center.y - 85), 6, IM_COL32(255, 255, 255, 255)); // eye
    draw->AddCircleFilled(ImVec2(center.x - 20, center.y - 85), 6, IM_COL32(255, 255, 255, 255));
    draw->AddCircleFilled(ImVec2(center.x - 50, center.y - 85), 3, IM_COL32(0, 0, 0, 255));
    draw->AddCircleFilled(ImVec2(center.x - 20, center.y - 85), 3, IM_COL32(0, 0, 0, 255));
}

bool InitOpenXRVulkan()
{
    Log("Init OpenXR + Vulkan...");
    // TODO: full OpenXR vulkan enable2 setup from game or new session
    g_useVulkan = true;
    Log("Vulkan backend locked");
    return true;
}

bool InitOpenXRGLES()
{
    Log("Vulkan failed, trying OpenGL ES...");
    // TODO: XR_KHR_opengl_es_enable
    g_useVulkan = false;
    Log("OpenGL ES backend locked");
    return true;
}

void InitStandaloneVRImGui()
{
    InitLog();
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;
    SetupOrangeKittyStyle();

    if (!InitOpenXRVulkan())
        InitOpenXRGLES();

    Log("Standalone VR ImGui ready");
}

void RenderVRMenu()
{
    if (g_useVulkan)
        ImGui_ImplVulkan_NewFrame();
    else
        ImGui_ImplOpenGL3_NewFrame();

    ImGui::NewFrame();
    DrawKittyBackground();

    ImGui::SetNextWindowSize(ImVec2(700, 500), ImGuiCond_FirstUseEver);
    ImGui::Begin("VR Menu");
    ImGui::Text("Standalone OpenXR - Orange Kitty");
    if (ImGui::Button("Fly")) {}
    if (ImGui::Button("ESP")) {}
    ImGui::SliderFloat("Speed", &speed, 1.f, 25.f);
    ImGui::End();

    ImGui::Render();

    if (g_useVulkan)
        ImGui_ImplVulkan_RenderDrawData(ImGui::GetDrawData(), nullptr);
    else
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

    // XrCompositionLayerQuad submit in local space
}

void Shutdown()
{
    Log("Shutdown");
    if (g_useVulkan)
        ImGui_ImplVulkan_Shutdown();
    else
        ImGui_ImplOpenGL3_Shutdown();
    ImGui::DestroyContext();
    g_log.close();
}
