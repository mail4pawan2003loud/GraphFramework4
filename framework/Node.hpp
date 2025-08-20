#ifndef NODE_HPP__
#define NODE_HPP__

#include <string>
#include <atomic>
#include "trace.hpp"

namespace srib {

class Node {
public:
    Node(const std::string& name) : name(name), frameId(-1) {}
    virtual ~Node() = default;

    void setFrameId(int id) { frameId = id; }

    virtual void process() = 0;

protected:
    std::string name;
    int frameId;
};

} // namespace srib

#endif // NODE_HPP__
