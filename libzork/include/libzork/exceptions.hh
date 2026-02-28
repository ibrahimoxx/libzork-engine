#ifndef LIBZORK_EXCEPTIONS_HH
#define LIBZORK_EXCEPTIONS_HH

#include <stdexcept>
#include <string>

namespace libzork {

class RunnerInterrupt : public std::runtime_error {
public:
    explicit RunnerInterrupt(const std::string& msg) : std::runtime_error(msg) {}
};

class RunnerQuit : public RunnerInterrupt {
public:
    explicit RunnerQuit(const std::string& msg = "Quit") : RunnerInterrupt(msg) {}
};

} // namespace libzork

#endif // LIBZORK_EXCEPTIONS_HH
