#ifndef LIBZORK_STORY_NODE_IMPL_HH
#define LIBZORK_STORY_NODE_IMPL_HH

#include "libzork/story/node.hh"

namespace libzork::story {

class Choice {
public:
    const Node* target;
    std::string text;
    std::vector<std::unique_ptr<vars::Condition>> conditions;
    std::vector<std::unique_ptr<vars::Action>> actions;

    Choice(const Node* target, const std::string& text,
           std::vector<std::unique_ptr<vars::Condition>> conds,
           std::vector<std::unique_ptr<vars::Action>> acts)
        : target(target), text(text), conditions(std::move(conds)), actions(std::move(acts)) {}
};

class NodeImpl : public Node {
private:
    std::string name_;
    std::string text_;
    std::vector<Choice> choices_;

public:
    NodeImpl(const std::string& name, const std::string& text)
        : name_(name), text_(text) {}

    const std::string& get_name() const override { return name_; }
    const std::string& get_text() const override { return text_; }
    const Node* get_choice(std::size_t index, bool check_conditions = true) const override;
    std::vector<std::string> list_choices(bool check_conditions = true) const override;
    void add_choice(const Node* other, const std::string& text,
                    std::vector<std::unique_ptr<vars::Condition>> conditions = {},
                    std::vector<std::unique_ptr<vars::Action>> actions = {}) override;
};

const NodeImpl& to_impl(const Node& node);
NodeImpl& to_impl(Node& node);

} // namespace libzork::story

#endif // LIBZORK_STORY_NODE_IMPL_HH
