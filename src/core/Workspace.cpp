#include "core/Workspace.h"

#include <algorithm>

namespace mca {

Workspace::Workspace(WorkspaceKind kind) : kind_(kind) {}

std::string_view Workspace::name() const noexcept {
    switch (kind_) {
        case WorkspaceKind::Modeling: return "Modeling";
        case WorkspaceKind::Animation: return "Animation";
        case WorkspaceKind::Rendering: return "Rendering";
    }
    return "Unknown";
}

WorkspaceManager::WorkspaceManager()
    : available_{WorkspaceKind::Modeling, WorkspaceKind::Animation, WorkspaceKind::Rendering} {}

bool WorkspaceManager::setActive(WorkspaceKind kind) {
    const auto found = std::find(available_.begin(), available_.end(), kind);
    if (found == available_.end()) return false;
    active_ = kind;
    return true;
}

} // namespace mca
