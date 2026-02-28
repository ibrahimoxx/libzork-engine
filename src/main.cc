#include <iostream>
#include <memory>
#include "options.hh"
#include "libzork/story/story.hh"
#include "libzork/runner/choice.hh"
#include "libzork/runner/smart.hh"
#include "libzork/runner/html.hh"
#include "libzork/exceptions.hh"

int main(int argc, char** argv) {
    Options opts = parse_options(argc, argv);
    if (opts.story_path.empty()) {
        std::cerr << "Usage: " << argv[0] << " --story <path> [--smart <synonyms_path>] [--html <output_dir>]\n";
        return 1;
    }

    try {
        auto story = libzork::story::make_story(opts.story_path);

        if (!opts.html_dir.empty()) {
            auto runner = libzork::runner::make_html_runner(std::move(story), opts.html_dir);
            runner->run();
        } else if (!opts.synonyms_path.empty()) {
            auto runner = libzork::runner::make_smart_runner(std::move(story), opts.synonyms_path);
            runner->run();
        } else {
            libzork::runner::ChoiceRunner runner(std::move(story));
            runner.run();
        }
    } catch (const libzork::RunnerQuit& e) {
        // Normal exit
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }

    return 0;
}
