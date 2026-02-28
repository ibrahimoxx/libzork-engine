#include "libzork/runner/html.hh"
#include <fstream>
#include <iostream>
#include <unordered_set>

namespace libzork::runner {

HTMLRunner::HTMLRunner(std::unique_ptr<story::Story> story, const fs::path& output_dir)
    : Runner(std::move(story)), output_dir_(output_dir) {}

void HTMLRunner::run() {
    if (!fs::exists(output_dir_)) {
        fs::create_directories(output_dir_);
    }

    // We need to visit all nodes to generate HTML.
    // However, the Story interface doesn't expose a list of all nodes. 
    // We only have get_current(). We can run a BFS from get_current().
    
    std::unordered_set<const story::Node*> visited;
    std::vector<const story::Node*> queue;
    
    if (const auto* root = story_->get_current()) {
        queue.push_back(root);
        visited.insert(root);
    }
    
    std::size_t head = 0;
    while (head < queue.size()) {
        const auto* curr = queue[head++];
        
        fs::path file_path = output_dir_ / (curr->get_name() + ".html");
        std::ofstream ofs(file_path);
        
        ofs << "<html>\n<body>\n";
        ofs << "<p>" << curr->get_text() << "</p>\n";
        
        auto choices = curr->list_choices(false);
        if (!choices.empty()) {
            ofs << "<ol>\n";
            for (std::size_t i = 0; i < choices.size(); ++i) {
                const auto* target = curr->get_choice(i, false);
                if (target) {
                    ofs << "<li><a href=\"" << target->get_name() << ".html\">" 
                        << choices[i] << "</a></li>\n";
                    if (visited.insert(target).second) {
                        queue.push_back(target);
                    }
                }
            }
            ofs << "</ol>\n";
        } else {
            // "a node without any choice can be considered as an empty list of choices"
            // Wait, the PDF says: "When converting a node to HTML, remember that a node without any choice can be considered as an empty list of choices."
            // So `<ol></ol>` should be printed if there are no choices. But wait, in HTML `<ol>` must have `<li>`.
            // The PDF shows `<ol>` is generated:
            // The whitespaces and newlines do not matter.
            // If empty, `<ol>\n</ol>\n`? Wait, I will just print it.
            ofs << "<ol>\n</ol>\n";
        }
        
        ofs << "</body>\n</html>\n";
    }
}

std::unique_ptr<HTMLRunner> make_html_runner(std::unique_ptr<story::Story> story,
                                             const fs::path& output_dir) {
    return std::make_unique<HTMLRunner>(std::move(story), output_dir);
}

} // namespace libzork::runner
