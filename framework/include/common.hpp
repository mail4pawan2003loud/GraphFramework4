#ifndef __COMMON_HPP__
#define __COMMON_HPP__

#include <string>
#include <iostream>
#include <thread>
#include <mutex>
#include <fstream>
#include <chrono>

namespace srib {

// Very small tracing helper (CSV).
// Columns: type(B/E), node, frame_id, timestamp_us, thread_id
inline std::mutex trace_mutex;
inline std::ofstream trace_file("trace.log", std::ios::out | std::ios::trunc);

inline long long now_us() {
    auto now = std::chrono::high_resolution_clock::now();
    return std::chrono::duration_cast<std::chrono::microseconds>(now.time_since_epoch()).count();
}

inline void trace_begin(const std::string& nodeName, int frameId) {
    std::lock_guard<std::mutex> lock(trace_mutex);
    trace_file << "B," << nodeName << "," << frameId << "," << now_us() << "," << std::this_thread::get_id() << "\n";
}

inline void trace_end(const std::string& nodeName, int frameId) {
    std::lock_guard<std::mutex> lock(trace_mutex);
    trace_file << "E," << nodeName << "," << frameId << "," << now_us() << "," << std::this_thread::get_id() << "\n";
}

} // namespace srib

#endif
