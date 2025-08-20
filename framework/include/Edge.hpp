#ifndef __EDGE_HPP__
#define __EDGE_HPP__

#include "Node.hpp"

namespace srib {

struct Edge {
    Node* src;
    Node* dst;
};

} // namespace srib

#endif
