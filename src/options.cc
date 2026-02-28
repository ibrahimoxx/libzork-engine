#include "options.hh"
#include <stdexcept>
#include <iostream>

Options parse_options(int argc, char** argv) {
    Options opts;
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--story" && i + 1 < argc) {
            opts.story_path = argv[++i];
        } else if (arg == "--smart" && i + 1 < argc) {
            opts.synonyms_path = argv[++i];
        } else if (arg == "--html" && i + 1 < argc) {
            opts.html_dir = argv[++i];
        } else {
            std::cerr << "Unknown option or missing argument: " << arg << "\n";
        }
    }
    return opts;
}
