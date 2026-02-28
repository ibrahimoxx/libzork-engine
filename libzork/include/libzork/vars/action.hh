#ifndef LIBZORK_VARS_ACTION_HH
#define LIBZORK_VARS_ACTION_HH

#include <string>
#include <memory>
#include "libzork/store/store.hh"

namespace libzork::vars {

class Action {
public:
    virtual ~Action() = default;
    virtual void apply() = 0;
};

std::unique_ptr<Action> make_action(store::Store& store, const std::string& variable,
                                    const std::string& action, int value);

} // namespace libzork::vars

#endif // LIBZORK_VARS_ACTION_HH
