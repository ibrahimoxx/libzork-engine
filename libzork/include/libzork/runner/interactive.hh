#ifndef LIBZORK_RUNNER_INTERACTIVE_HH
#define LIBZORK_RUNNER_INTERACTIVE_HH

#include <iostream>
#include "libzork/runner/runner.hh"

namespace libzork::runner {

class InteractiveRunner : public Runner {
protected:
    std::istream& is_;
    std::ostream& os_;

    virtual void print_script() const;
    virtual void process_input() = 0;
public:
    InteractiveRunner(std::unique_ptr<story::Story> story,
                      std::istream& is = std::cin,
                      std::ostream& os = std::cout);
    void run() override;
};

} // namespace libzork::runner

#endif // LIBZORK_RUNNER_INTERACTIVE_HH
