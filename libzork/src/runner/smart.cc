#include "libzork/runner/smart.hh"
#include "libzork/exceptions.hh"
#include "libzork/store/store.hh"
#include <yaml-cpp/yaml.h>
#include <cctype>
#include <fstream>
#include <sstream>
#include <map>

namespace libzork::runner {

// Private definitions for synonyms handling
struct SmartRunnerImpl {
    std::map<std::string, std::unordered_set<std::string>> synonyms;
};
static SmartRunnerImpl* g_smart_impl = nullptr;

std::unordered_set<std::string> SmartRunner::tokenize(const std::string& str) const {
    std::unordered_set<std::string> tokens;
    std::string current;
    for (char c : str) {
        if (std::isalnum(c)) {
            current += std::tolower(c);
        } else {
            if (!current.empty()) {
                tokens.insert(current);
                current.clear();
            }
        }
    }
    if (!current.empty()) tokens.insert(current);

    if (g_smart_impl) {
        std::unordered_set<std::string> filtered;
        for (const auto& t : tokens) {
            // "Eliminate all elements not listed in the synonym dataset."
            bool found = false;
            for (const auto& [word, syns] : g_smart_impl->synonyms) {
                if (word == t || syns.contains(t)) {
                    found = true;
                    break;
                }
            }
            if (found) filtered.insert(t);
        }
        return filtered;
    }
    return tokens;
}

bool SmartRunner::has_unmatched_token(const std::unordered_set<std::string>& user_tokens,
                                      const std::unordered_set<std::string>& choice_tokens) const {
    for (const auto& ct : choice_tokens) {
        bool matched = false;
        // The word itself or one of its synonyms must be in user_tokens
        std::unordered_set<std::string> allowed = {ct};
        if (g_smart_impl && g_smart_impl->synonyms.contains(ct)) {
            for (const auto& s : g_smart_impl->synonyms[ct]) allowed.insert(s);
        }
        
        for (const auto& a : allowed) {
            if (user_tokens.contains(a)) {
                matched = true;
                break;
            }
        }
        if (!matched) return true;
    }
    return false;
}

void SmartRunner::print_script() const {
    // Only print Node text, no choices displayed in SmartRunner
    InteractiveRunner::print_script();
}

void SmartRunner::process_input() {
    const auto* current = story_->get_current();
    if (!current) return;
    
    auto choices = current->list_choices();

    std::string line;
    if (!std::getline(is_, line)) {
        throw RunnerQuit();
    }

    if (!line.empty() && line[0] == '.') {
        std::istringstream iss(line);
        std::string cmd;
        iss >> cmd;
        if (cmd == ".quit") throw RunnerQuit();
        if (cmd == ".brief") return;
        if (cmd == ".jump") throw RunnerInterrupt("Do you expect me to applaud?");
        if (cmd == ".shout") throw RunnerInterrupt("Aaaarrrrgggghhhh!");
        if (cmd == ".inventory") {
            auto inv = story_->get_store()->get_inventory();
            std::ostringstream voss;
            for (const auto& [k, v] : inv) {
                voss << k << ": " << v << "\n";
            }
            std::string s = voss.str();
            if (!s.empty()) s.pop_back(); // remove last newline
            throw RunnerInterrupt(s);
        }
        if (cmd == ".undo") {
            auto* undo_store = dynamic_cast<const store::UndoStore*>(story_->get_store());
            if (undo_store && const_cast<store::UndoStore*>(undo_store)->undo()) return;
            throw RunnerInterrupt("Nothing to undo.");
        }
        if (cmd == ".redo") {
            auto* undo_store = dynamic_cast<const store::UndoStore*>(story_->get_store());
            if (undo_store && const_cast<store::UndoStore*>(undo_store)->redo()) return;
            throw RunnerInterrupt("Nothing to redo.");
        }
        if (cmd == ".save") {
            std::string path;
            iss >> path;
            auto* save_store = dynamic_cast<const store::SaveStore*>(story_->get_store());
            if (save_store) {
                std::ofstream ofs(path);
                if (!ofs) throw RunnerInterrupt("Could not open file " + path);
                save_store->save(ofs);
                throw RunnerInterrupt("Saved the game to " + path);
            }
            return;
        }
        if (cmd == ".restore") {
            std::string path;
            iss >> path;
            auto* save_store = dynamic_cast<const store::SaveStore*>(story_->get_store());
            if (save_store) {
                std::ifstream ifs(path);
                if (!ifs) throw RunnerInterrupt("Could not open file " + path);
                const_cast<store::SaveStore*>(save_store)->restore(ifs, *story_);
                // Force reprint or refresh
                return;
            }
        }
        throw RunnerInterrupt("Unknown command");
    }

    auto user_tokens = tokenize(line);
    if (user_tokens.empty()) {
        os_ << "I beg your pardon?\n";
        return;
    }

    int match_idx = -1;
    for (std::size_t i = 0; i < choices.size(); ++i) {
        auto choice_tokens = tokenize(choices[i]);
        if (!has_unmatched_token(user_tokens, choice_tokens)) {
            match_idx = i;
            break;
        }
    }

    if (match_idx == -1) {
        os_ << "I beg your pardon?\n";
        return;
    }

    auto* undo_store = dynamic_cast<const store::UndoStore*>(story_->get_store());
    if (undo_store) const_cast<store::UndoStore*>(undo_store)->new_state();

    const story::Node* next = current->get_choice(match_idx, true);
    story_->set_current(next);
}

std::unique_ptr<SmartRunner> make_smart_runner(std::unique_ptr<story::Story> story,
                                               const fs::path& synonyms_path,
                                               std::istream& is,
                                               std::ostream& os) {
    if (!g_smart_impl) {
        g_smart_impl = new SmartRunnerImpl();
    }
    try {
        YAML::Node root = YAML::LoadFile(synonyms_path.string());
        for (const auto& entry : root) {
            std::string word = entry["word"].as<std::string>();
            std::unordered_set<std::string> syns;
            if (entry["synonyms"]) {
                for (const auto& s : entry["synonyms"]) {
                    syns.insert(s.as<std::string>());
                }
            }
            g_smart_impl->synonyms[word] = syns;
        }
    } catch (...) {}
    
    return std::make_unique<SmartRunner>(std::move(story), is, os);
}

} // namespace libzork::runner
