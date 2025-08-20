#ifndef TRACE_HPP__
#define TRACE_HPP__

#include <fstream>
#include <mutex>
#include <chrono>
#include <thread>

namespace srib {

inline std::mutex traceMutex;
inline std::ofstream traceFile("trace.log", std::ios::out);

inline void traceBegin(const std::string& name, int frameId) {
    auto now = std::chrono::high_resolution_clock::now().time_since_epoch();
    auto us = std::chrono::duration_cast<std::chrono::microseconds>(now).count();
    std::lock_guard<std::mutex> lock(traceMutex);
    traceFile << "BEGIN," << name << "," << frameId << "," << us
              << "," << std::this_thread::get_id() << "\n";
}

inline void traceEnd(const std::string& name, int frameId) {
    auto now = std::chrono::high_resolution_clock::now().time_since_epoch();
    auto us = std::chrono::duration_cast<std::chrono::microseconds>(now).count();
    std::lock_guard<std::mutex> lock(traceMutex);
    traceFile << "END," << name << "," << frameId << "," << us
              << "," << std::this_thread::get_id() << "\n";
}

} // namespace srib

#endif // TRACE_HPP__
