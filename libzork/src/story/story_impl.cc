#include "story_impl.hh"
#include "../store/store_impl.hh"
#include "libzork/vars/condition.hh"
#include "libzork/vars/action.hh"
#include <yaml-cpp/yaml.h>
#include <iostream>

namespace libzork::story {

std::unique_ptr<Story> make_story(const fs::path& path) {
    YAML::Node root = YAML::LoadFile(path.string());
    
    std::string title = root["title"] ? root["title"].as<std::string>() : "Untitled";
    std::string scripts_path_str = root["scripts-path"] ? root["scripts-path"].as<std::string>() : ".";
    fs::path scripts_dir = path.parent_path() / scripts_path_str;

    auto story_obj = std::make_unique<StoryImpl>(title);
    auto store = std::make_unique<store::StoreImpl>();

    if (root["variables"]) {
        for (const auto& var_node : root["variables"]) {
            std::string name = var_node["name"].as<std::string>();
            int value = var_node["value"] ? var_node["value"].as<int>() : 0;
            store->set_variable(name, value);
        }
    }

    std::map<std::string, Node*> node_map;
    
    // First pass: create all nodes
    if (root["story"]) {
        for (const auto& node_yaml : root["story"]) {
            std::string name = node_yaml["name"].as<std::string>();
            std::string script_file = node_yaml["script"].as<std::string>();
            auto new_node = make_node(name, scripts_dir / script_file);
            node_map[name] = new_node.get();
            if (!story_obj->get_current()) {
                story_obj->set_current(new_node.get());
            }
            story_obj->add_node(std::move(new_node));
        }
    }

    // Second pass: link choices
    if (root["story"]) {
        for (const auto& node_yaml : root["story"]) {
            std::string name = node_yaml["name"].as<std::string>();
            Node* current_node = node_map[name];
            
            if (node_yaml["choices"]) {
                for (const auto& choice_yaml : node_yaml["choices"]) {
                    std::string target_name = choice_yaml["target"].as<std::string>();
                    std::string text = choice_yaml["text"] ? choice_yaml["text"].as<std::string>() : "";
                    Node* target_node = node_map[target_name];
                    
                    std::vector<std::unique_ptr<vars::Condition>> conditions;
                    if (choice_yaml["conditions"]) {
                        for (const auto& cond_yaml : choice_yaml["conditions"]) {
                            std::string c_name = cond_yaml["name"].as<std::string>();
                            std::string comp = cond_yaml["comparison"].as<std::string>();
                            int val = cond_yaml["value"] ? cond_yaml["value"].as<int>() : 0;
                            // comparison is a string like "equal", "greater", etc in the pdf
                            // "equal" (=), "not_equal" (!=), "greater" (>), "lower" (<), "greater_equal" (>=), "lower_equal" (<=)
                            std::string op = comp;
                            if (comp == "equal") op = "=";
                            else if (comp == "not_equal") op = "!=";
                            else if (comp == "greater") op = ">";
                            else if (comp == "lower") op = "<";
                            else if (comp == "greater_equal") op = ">=";
                            else if (comp == "lower_equal") op = "<=";
                            
                            conditions.push_back(vars::make_condition(*store, c_name, op, val));
                        }
                    }
                    
                    std::vector<std::unique_ptr<vars::Action>> actions;
                    if (choice_yaml["actions"]) {
                        for (const auto& act_yaml : choice_yaml["actions"]) {
                            std::string c_name = act_yaml["name"].as<std::string>();
                            std::string oper = act_yaml["operation"].as<std::string>(); // assign, add, sub
                            int val = act_yaml["value"] ? act_yaml["value"].as<int>() : 0;
                            actions.push_back(vars::make_action(*store, c_name, oper, val));
                        }
                    }
                    
                    current_node->add_choice(target_node, text, std::move(conditions), std::move(actions));
                }
            }
        }
    }

    story_obj->set_store(std::move(store));
    return story_obj;
}

std::ostream& StoryImpl::display(std::ostream& os) const {
    os << "digraph story {\n";
    for (const auto& node : nodes_) {
        auto choices = node->list_choices(false);
        if (!choices.empty()) {
            os << "  \"" << node->get_name() << "\" -> {";
            for (size_t i = 0; i < choices.size(); ++i) {
                const Node* t = node->get_choice(i, false);
                if (t) {
                    if (i > 0) os << " ";
                    os << "\"" << t->get_name() << "\"";
                }
            }
            os << "};\n";
        }
    }
    os << "}\n";
    return os;
}

const StoryImpl& to_impl(const Story& story) {
    return static_cast<const StoryImpl&>(story);
}

StoryImpl& to_impl(Story& story) {
    return static_cast<StoryImpl&>(story);
}

} // namespace libzork::story
