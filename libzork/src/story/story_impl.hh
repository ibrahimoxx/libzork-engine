#ifndef LIBZORK_STORY_STORY_IMPL_HH
#define LIBZORK_STORY_STORY_IMPL_HH

#include "libzork/story/story.hh"
#include "libzork/store/store.hh"
#include <vector>

namespace libzork::story {

class StoryImpl : public Story {
private:
    std::string title_;
    std::vector<std::unique_ptr<Node>> nodes_;
    std::unique_ptr<store::Store> store_;
    const Node* current_ = nullptr;

public:
    StoryImpl(const std::string& title) : title_(title) {}
    
    std::string get_title() const override { return title_; }
    const Node* get_current() const override { return current_; }
    void set_current(const Node* node) override { current_ = node; }
    const store::Store* get_store() const override { return store_.get(); }
    std::ostream& display(std::ostream& os) const override;

    void add_node(std::unique_ptr<Node> node) { nodes_.push_back(std::move(node)); }
    void set_store(std::unique_ptr<store::Store> s) { store_ = std::move(s); }
    const Node* get_node(const std::string& name) const {
        for (const auto& n : nodes_) {
            if (n->get_name() == name) return n.get();
        }
        return nullptr;
    }
};

const StoryImpl& to_impl(const Story& story);
StoryImpl& to_impl(Story& story);

} // namespace libzork::story

#endif // LIBZORK_STORY_STORY_IMPL_HH
