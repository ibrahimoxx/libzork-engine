#include "libzork/runner/interactive.hh"
#include "libzork/exceptions.hh"

namespace libzork::runner {

InteractiveRunner::InteractiveRunner(std::unique_ptr<story::Story> story,
                                     std::istream& is,
                                     std::ostream& os)
    : Runner(std::move(story)), is_(is), os_(os)
{}

void InteractiveRunner::print_script() const {
    const auto* current = story_->get_current();
    if (current) {
        os_ << current->get_text() << "\n";
    }
}

void InteractiveRunner::run() {
    while (true) {
        const auto* current = story_->get_current();
        if (!current) break;

        auto choices = current->list_choices();

        print_script();
        
        if (choices.empty()) {
            break;
        }

        bool valid_input = false;
        while (!valid_input) {
            os_ << "> ";
            try {
                process_input();
                valid_input = true;
            } catch (const RunnerQuit& e) {
                throw;
            } catch (const RunnerInterrupt& e) {
                os_ << e.what() << "\n";
            }
        }
    }
}

} // namespace libzork::runner
