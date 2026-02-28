#ifndef LIBZORK_VARS_CONDITION_HH
#define LIBZORK_VARS_CONDITION_HH

#include <string>
#include <memory>
#include "libzork/store/store.hh"

namespace libzork::vars {

class Condition {
public:
    virtual ~Condition() = default;
    virtual bool apply() const = 0;
};

std::unique_ptr<Condition> make_condition(const store::Store& store, const std::string& variable,
                                          const std::string& comparison, int value);

} // namespace libzork::vars

#endif // LIBZORK_VARS_CONDITION_HH
