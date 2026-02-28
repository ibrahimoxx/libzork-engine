#include "libzork/vars/action.hh"
#include "libzork/exceptions.hh"

namespace libzork::vars {

class ActionImpl : public Action {
private:
    store::Store& store_;
    std::string variable_;
    std::string operation_;
    int value_;

public:
    ActionImpl(store::Store& store, const std::string& variable,
               const std::string& operation, int value)
        : store_(store), variable_(variable), operation_(operation), value_(value) {}

    void apply() override {
        if (!store_.has_variable(variable_)) {
            store_.set_variable(variable_, 0);
        }
        int current = store_.get_variable(variable_);
        if (operation_ == "assign") {
            store_.set_variable(variable_, value_);
        } else if (operation_ == "add") {
            store_.set_variable(variable_, current + value_);
        } else if (operation_ == "sub") {
            store_.set_variable(variable_, current - value_);
        } else {
            throw RunnerInterrupt("Invalid action operation");
        }
    }
};

std::unique_ptr<Action> make_action(store::Store& store, const std::string& variable,
                                    const std::string& action, int value) {
    if (action != "assign" && action != "add" && action != "sub") {
        throw RunnerInterrupt("Invalid action operator: " + action);
    }
    return std::make_unique<ActionImpl>(store, variable, action, value);
}

} // namespace libzork::vars
