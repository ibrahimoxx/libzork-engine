#include "libzork/vars/condition.hh"
#include "libzork/exceptions.hh"

namespace libzork::vars {

class ConditionImpl : public Condition {
private:
    const store::Store& store_;
    std::string variable_;
    std::string comparison_;
    int value_;

public:
    ConditionImpl(const store::Store& store, const std::string& variable,
                  const std::string& comparison, int value)
        : store_(store), variable_(variable), comparison_(comparison), value_(value) {}

    bool apply() const override {
        int current = store_.get_variable(variable_);
        if (comparison_ == "=") return current == value_;
        if (comparison_ == "!=") return current != value_;
        if (comparison_ == ">") return current > value_;
        if (comparison_ == "<") return current < value_;
        if (comparison_ == ">=") return current >= value_;
        if (comparison_ == "<=") return current <= value_;
        throw RunnerInterrupt("Invalid condition comparison");
    }
};

std::unique_ptr<Condition> make_condition(const store::Store& store, const std::string& variable,
                                          const std::string& comparison, int value) {
    if (comparison != "=" && comparison != "!=" && comparison != ">" && comparison != "<" &&
        comparison != ">=" && comparison != "<=") {
        throw RunnerInterrupt("Invalid comparison operator: " + comparison);
    }
    return std::make_unique<ConditionImpl>(store, variable, comparison, value);
}

} // namespace libzork::vars
