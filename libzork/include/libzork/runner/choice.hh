#ifndef LIBZORK_RUNNER_CHOICE_HH
#define LIBZORK_RUNNER_CHOICE_HH

#include "libzork/runner/interactive.hh"

namespace libzork::runner {

class ChoiceRunner : public InteractiveRunner {
protected:
    void print_script() const override;
    void process_input() override;
public:
    using InteractiveRunner::InteractiveRunner;
};

} // namespace libzork::runner

#endif // LIBZORK_RUNNER_CHOICE_HH
