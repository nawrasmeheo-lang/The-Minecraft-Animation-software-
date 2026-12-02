#include "app/Application.h"

#include <GLFW/glfw3.h>
#include <imgui.h>
#include <backends/imgui_impl_glfw.h>
#include <backends/imgui_impl_opengl3.h>

#include <cstdio>

namespace mca {

Application::~Application() {
    if (ImGui::GetCurrentContext()) {
        ImGui_ImplOpenGL3_Shutdown();
        ImGui_ImplGlfw_Shutdown();
        ImGui::DestroyContext();
    }
    if (window_) glfwDestroyWindow(window_);
    glfwTerminate();
}

int Application::run() {
    if (glfwInit() != GLFW_TRUE) return 1;

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#if defined(__APPLE__)
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);
#endif

    window_ = glfwCreateWindow(1440, 900, "Minecraft Animation Studio", nullptr, nullptr);
    if (!window_) return 1;
    glfwMakeContextCurrent(window_);
    glfwSwapInterval(1);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
    ImGui::StyleColorsDark();

    ImGui_ImplGlfw_InitForOpenGL(window_, true);
    if (!ImGui_ImplOpenGL3_Init("#version 330")) return 1;

    while (!glfwWindowShouldClose(window_)) {
        glfwPollEvents();
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        drawInterface();

        ImGui::Render();
        int width = 0, height = 0;
        glfwGetFramebufferSize(window_, &width, &height);
        glViewport(0, 0, width, height);
        glClearColor(0.075f, 0.085f, 0.11f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        glfwSwapBuffers(window_);
    }
    return 0;
}

void Application::drawInterface() {
    ImGui::DockSpaceOverViewport(0, ImGui::GetMainViewport());

    ImGui::Begin("Project");
    ImGui::TextUnformatted("Minecraft Animation Studio");
    ImGui::Separator();
    ImGui::TextUnformatted("New project");
    ImGui::TextUnformatted("Open project");
    ImGui::End();

    ImGui::Begin("Workspace");
    const auto active = workspaces_.activeKind();
    for (const auto kind : workspaces_.available()) {
        const char* label = "Unknown";
        switch (kind) {
            case WorkspaceKind::Modeling: label = "Modeling"; break;
            case WorkspaceKind::Animation: label = "Animation"; break;
            case WorkspaceKind::Rendering: label = "Rendering"; break;
        }
        if (ImGui::Selectable(label, active == kind)) {
            workspaces_.setActive(kind);
        }
    }
    ImGui::End();

    ImGui::Begin("Viewport");
    ImGui::TextUnformatted("3D viewport foundation");
    ImGui::TextUnformatted("The scene renderer will be added in milestone 2.");
    ImGui::End();

    ImGui::Begin("Properties");
    ImGui::TextUnformatted("Select an object to inspect its properties.");
    ImGui::End();

    ImGui::Begin("Timeline");
    ImGui::TextUnformatted("Animation timeline will be added in milestone 4.");
    ImGui::End();
}

} // namespace mca
