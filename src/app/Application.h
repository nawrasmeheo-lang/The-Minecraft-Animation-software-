#pragma once

#include "core/Workspace.h"

struct GLFWwindow;

namespace mca {

class Application {
public:
    Application() = default;
    ~Application();

    int run();

private:
    void drawInterface();

    GLFWwindow* window_{nullptr};
    WorkspaceManager workspaces_;
};

} // namespace mca
