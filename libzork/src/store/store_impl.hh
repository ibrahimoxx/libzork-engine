#ifndef LIBZORK_STORE_STORE_IMPL_HH
#define LIBZORK_STORE_STORE_IMPL_HH

#include "libzork/store/store.hh"
#include <vector>

namespace libzork::store {

struct State {
    const story::Node* active_node;
    std::map<std::string, int> variables;
};

class StoreImpl : public UndoStore, public SaveStore {
private:
    const story::Node* active_node_ = nullptr;
    std::map<std::string, int> variables_;
    
    std::vector<State> history_;
    std::size_t history_index_ = 0;

public:
    const story::Node* get_active_node() const override { return active_node_; }
    void set_active_node(const story::Node* node) override { active_node_ = node; }

    bool has_variable(const std::string& name) const override { return variables_.contains(name); }
    int get_variable(const std::string& name) const override {
        auto it = variables_.find(name);
        return it != variables_.end() ? it->second : 0;
    }
    void set_variable(const std::string& name, int value) override { variables_[name] = value; }
    std::map<std::string, int> get_inventory() const override;

    bool undo() override;
    bool redo() override;
    void new_state() override;

    void save(std::ostream& os) const override;
    void restore(std::istream& is, const story::Story& story) override;
};

} // namespace libzork::store

#endif // LIBZORK_STORE_STORE_IMPL_HH
