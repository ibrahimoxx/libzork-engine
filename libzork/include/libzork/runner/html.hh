#ifndef LIBZORK_RUNNER_HTML_HH
#define LIBZORK_RUNNER_HTML_HH

#include "libzork/runner/runner.hh"
#include <filesystem>

namespace fs = std::filesystem;

namespace libzork::runner {

class HTMLRunner : public Runner {
protected:
    fs::path output_dir_;
public:
    HTMLRunner(std::unique_ptr<story::Story> story, const fs::path& output_dir);
    void run() override;
};

std::unique_ptr<HTMLRunner> make_html_runner(std::unique_ptr<story::Story> story,
                                             const fs::path& output_dir);

} // namespace libzork::runner

#endif // LIBZORK_RUNNER_HTML_HH
