#ifndef LIBZORK_RUNNER_SMART_HH
#define LIBZORK_RUNNER_SMART_HH

#include "libzork/runner/interactive.hh"
#include <filesystem>
#include <unordered_set>

namespace fs = std::filesystem;

namespace libzork::runner {

class SmartRunner : public InteractiveRunner {
protected:
    void print_script() const override;
    void process_input() override;
public:
    using InteractiveRunner::InteractiveRunner;
    
    std::unordered_set<std::string> tokenize(const std::string& str) const;
    bool has_unmatched_token(const std::unordered_set<std::string>& user_tokens,
                             const std::unordered_set<std::string>& choice_tokens) const;
};

std::unique_ptr<SmartRunner> make_smart_runner(std::unique_ptr<story::Story> story,
                                               const fs::path& synonyms_path,
                                               std::istream& is = std::cin,
                                               std::ostream& os = std::cout);

} // namespace libzork::runner

#endif // LIBZORK_RUNNER_SMART_HH
