#include "store_impl.hh"
#include "libzork/story/story.hh"
#include "../story/story_impl.hh"
#include <yaml-cpp/yaml.h>
#include "libzork/exceptions.hh"

namespace libzork::store {

std::map<std::string, int> StoreImpl::get_inventory() const {
    std::map<std::string, int> inv;
    for (const auto& [k, v] : variables_) {
        // Exclude variables that end with '_' for inventory
        if (!k.empty() && k.back() != '_' && v > 0) {
            inv[k] = v;
        }
    }
    return inv;
}

void StoreImpl::new_state() {
    State current_state{active_node_, variables_};
    
    // Clear redo history
    if (history_index_ < history_.size()) {
        history_.erase(history_.begin() + history_index_, history_.end());
    }
    
    history_.push_back(current_state);
    history_index_++;
}

bool StoreImpl::undo() {
    if (history_index_ < 2) return false;
    history_index_--;
    const auto& s = history_[history_index_ - 1];
    active_node_ = s.active_node;
    variables_ = s.variables;
    return true;
}

bool StoreImpl::redo() {
    if (history_index_ >= history_.size()) return false;
    const auto& s = history_[history_index_];
    active_node_ = s.active_node;
    variables_ = s.variables;
    history_index_++;
    return true;
}

void StoreImpl::save(std::ostream& os) const {
    YAML::Node out;
    if (active_node_) {
        out["active-node"] = active_node_->get_name();
    } else {
        out["active-node"] = YAML::Null;
    }
    
    YAML::Node vars;
    for (const auto& [k, v] : variables_) {
        vars[k] = v;
    }
    out["variables"] = vars;
    
    os << out << "\n";
}

void StoreImpl::restore(std::istream& is, const story::Story& story) {
    YAML::Node in;
    try {
        in = YAML::Load(is);
    } catch (...) {
        throw RunnerInterrupt("Invalid backup file format");
    }

    if (in["active-node"] && !in["active-node"].IsNull()) {
        std::string node_name = in["active-node"].as<std::string>();
        const story::StoryImpl& story_impl = story::to_impl(story);
        active_node_ = story_impl.get_node(node_name);
    } else {
        active_node_ = nullptr;
    }

    if (in["variables"]) {
        variables_.clear();
        for (auto it = in["variables"].begin(); it != in["variables"].end(); ++it) {
            variables_[it->first.as<std::string>()] = it->second.as<int>();
        }
    }

    history_.clear();
    history_index_ = 0;
}

} // namespace libzork::store
