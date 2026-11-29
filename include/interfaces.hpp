#ifndef INTERFACES_HPP
#define INTERFACES_HPP
#include <istream>
#include <ostream>
class Printable {
public:
    virtual ~Printable() = default;
    virtual void print(std::ostream& out) const = 0;
};

class Serializable {
public:
    virtual ~Serializable() = default;
    virtual void save(std::ostream& out) const = 0;
    virtual void load(std::istream& in) = 0;
};

#endif
