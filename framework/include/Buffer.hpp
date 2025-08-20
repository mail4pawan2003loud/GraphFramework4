#ifndef __BUFFER_HPP__
#define __BUFFER_HPP__

#include <vector>

namespace srib {

template <typename T>
class Buffer {
public:
    Buffer(size_t size = 0) : data(size) {}
    std::vector<T> data;
};

} // namespace srib

#endif
