#ifndef LIBZORK_STORE_STORE_HH
#define LIBZORK_STORE_STORE_HH

#include <string>
#include <map>
#include <iostream>

namespace libzork::story {
    class Node;
    class Story;
}

namespace libzork::store {

class Store {
public:
    virtual ~Store() = default;
    virtual const story::Node* get_active_node() const = 0;
    virtual void set_active_node(const story::Node* node) = 0;

    virtual bool has_variable(const std::string& name) const = 0;
    virtual int get_variable(const std::string& name) const = 0;
    virtual void set_variable(const std::string& name, int value) = 0;
    virtual std::map<std::string, int> get_inventory() const = 0;
};

class UndoStore : public virtual Store {
public:
    virtual ~UndoStore() = default;
    virtual bool undo() = 0;
    virtual bool redo() = 0;
    virtual void new_state() = 0;
};

class SaveStore : public virtual Store {
public:
    virtual ~SaveStore() = default;
    virtual void save(std::ostream& os) const = 0;
    virtual void restore(std::istream& is, const story::Story& story) = 0;
};

} // namespace libzork::store

#endif // LIBZORK_STORE_STORE_HH
