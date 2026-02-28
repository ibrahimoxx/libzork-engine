#ifndef OPTIONS_HH
#define OPTIONS_HH

#include <string>

struct Options {
    std::string story_path;
    std::string synonyms_path;
    std::string html_dir;
};

Options parse_options(int argc, char** argv);

#endif // OPTIONS_HH
