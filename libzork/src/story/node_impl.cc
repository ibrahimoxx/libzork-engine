#include "node_impl.hh"
#include "libzork/vars/condition.hh"
#include "libzork/vars/action.hh"
#include <fstream>
#include <sstream>

namespace libzork::story {

std::unique_ptr<Node> make_node(const std::string& name, const fs::path& script_path) {
    std::ifstream file(script_path);
    std::string text;
    if (file) {
        std::ostringstream ss;
        ss << file.rdbuf();
        text = ss.str();
    }
    return std::make_unique<NodeImpl>(name, text);
}

const Node* NodeImpl::get_choice(std::size_t index, bool check_conditions) const {
    std::size_t current_index = 0;
    for (const auto& c : choices_) {
        bool available = true;
        if (check_conditions) {
            for (const auto& cond : c.conditions) {
                if (!cond->apply()) {
                    available = false;
                    break;
                }
            }
        }
        
        if (available || !check_conditions) {
            if (current_index == index) {
                if (check_conditions) {
                    // Apply actions uniquely since we made this choice
                    for (const auto& act : c.actions) {
                        act->apply();
                    }
                }
                return c.target;
            }
            current_index++;
        }
    }
    return nullptr;
}

std::vector<std::string> NodeImpl::list_choices(bool check_conditions) const {
    std::vector<std::string> res;
    for (const auto& c : choices_) {
        bool available = true;
        if (check_conditions) {
            for (const auto& cond : c.conditions) {
                if (!cond->apply()) {
                    available = false;
                    break;
                }
            }
        }
        if (available || !check_conditions) {
            res.push_back(c.text);
        }
    }
    return res;
}

void NodeImpl::add_choice(const Node* other, const std::string& text,
                          std::vector<std::unique_ptr<vars::Condition>> conditions,
                          std::vector<std::unique_ptr<vars::Action>> actions) {
    choices_.emplace_back(other, text, std::move(conditions), std::move(actions));
}

const NodeImpl& to_impl(const Node& node) {
    return static_cast<const NodeImpl&>(node);
}

NodeImpl& to_impl(Node& node) {
    return static_cast<NodeImpl&>(node);
}

} // namespace libzork::story
