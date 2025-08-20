#ifndef __NODE_HPP__
#define __NODE_HPP__

#include <string>

namespace srib {

class Node {
public:
    explicit Node(std::string name) : name_(std::move(name)) {}
    virtual ~Node() = default;

    virtual void process(int frameId) = 0;
    const std::string& name() const { return name_; }

private:
    std::string name_;
};

} // namespace srib

#endif
