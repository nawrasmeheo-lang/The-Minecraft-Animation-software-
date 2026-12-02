#pragma once

#include <string>
#include <string_view>
#include <vector>

namespace mca {

enum class WorkspaceKind {
    Modeling,
    Animation,
    Rendering
};

class Workspace {
public:
    explicit Workspace(WorkspaceKind kind);
    virtual ~Workspace() = default;

    [[nodiscard]] WorkspaceKind kind() const noexcept { return kind_; }
    [[nodiscard]] std::string_view name() const noexcept;

    virtual void onEnter() {}
    virtual void onExit() {}
    virtual void draw() = 0;

private:
    WorkspaceKind kind_;
};

class WorkspaceManager {
public:
    WorkspaceManager();

    [[nodiscard]] WorkspaceKind activeKind() const noexcept { return active_; }
    [[nodiscard]] const std::vector<WorkspaceKind>& available() const noexcept { return available_; }
    bool setActive(WorkspaceKind kind);

private:
    WorkspaceKind active_{WorkspaceKind::Modeling};
    std::vector<WorkspaceKind> available_;
};

} // namespace mca
