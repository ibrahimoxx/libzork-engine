#include "libzork/runner/choice.hh"
#include "libzork/exceptions.hh"
#include <string>

namespace libzork::runner {

void ChoiceRunner::print_script() const {
    InteractiveRunner::print_script();
    const auto* current = story_->get_current();
    if (!current) return;
    
    auto choices = current->list_choices();
    if (!choices.empty()) {
        os_ << "\n";
        for (std::size_t i = 0; i < choices.size(); ++i) {
            os_ << (i + 1) << ". " << choices[i] << "\n";
        }
        os_ << "\n";
    }
}

void ChoiceRunner::process_input() {
    const auto* current = story_->get_current();
    if (!current) return;
    
    auto choices = current->list_choices();
    if (choices.empty()) return;

    std::string line;
    if (!std::getline(is_, line)) {
        throw RunnerQuit();
    }

    try {
        std::size_t pos;
        int choice = std::stoi(line, &pos);
        if (pos != line.length() || choice < 1 || choice > static_cast<int>(choices.size())) {
            throw std::invalid_argument("");
        }
        const story::Node* next = current->get_choice(choice - 1, true);
        story_->set_current(next);
    } catch (...) {
        throw RunnerInterrupt("Please input an integer between 1 and " + std::to_string(choices.size()));
    }
}

} // namespace libzork::runner
