#ifndef LIBZORK_STORY_STORY_HH
#define LIBZORK_STORY_STORY_HH

#include <memory>
#include <string>
#include <filesystem>
#include <iostream>
#include "libzork/story/node.hh"
#include "libzork/store/store.hh"

namespace fs = std::filesystem;

namespace libzork::story {

class Story {
public:
    virtual ~Story() = default;
    virtual std::string get_title() const = 0;
    virtual const Node* get_current() const = 0;
    virtual void set_current(const Node* node) = 0;
    virtual const store::Store* get_store() const = 0;
    virtual std::ostream& display(std::ostream& os) const = 0;
};

std::unique_ptr<Story> make_story(const fs::path& path);

} // namespace libzork::story

#endif // LIBZORK_STORY_STORY_HH
