#pragma once
#include <ctime>
#include <exception>
#include <iostream>
#include <cstring>
#include <cassert>
#include <thread>
#include <chrono>
#ifdef _Timer
class Timer
{
    public:
    Timer()
    {
        _startTimePoint = std::chrono::high_resolution_clock::now();
    }
    ~Timer()
    {
        stop();
    }
    void stop()
    {
        std::chrono::time_point<std::chrono::high_resolution_clock> endTimePoint;
        endTimePoint  = std::chrono::high_resolution_clock::now();
        long long start = std::chrono::time_point_cast<std::chrono::microseconds>(_startTimePoint).time_since_epoch().count();
        long long end = std::chrono::time_point_cast<std::chrono::microseconds>(endTimePoint).time_since_epoch().count();
        long long duration = end - start;
        long double ms = duration * 0.001;
        std::cout << "Time elapsed: " << ms << " ms" << std::endl;
    }
    private:
    std::chrono::time_point<std::chrono::high_resolution_clock> _startTimePoint;
};
#endif
#ifdef _AllocationTracing
inline void* operator new(std::size_t size)
{
    void* ptr = malloc(size);
    if (!ptr)
        throw std::bad_alloc();
    std::cout << "[new] Allocated " << size << " bytes at " << ptr << '\n';
    return ptr;
}
inline void* operator new[](std::size_t size)
{
    void* ptr = malloc(size);
    if (!ptr)
        throw std::bad_alloc();
    std::cout << "[new[]] Allocated " << size << " bytes at " << ptr << '\n';
    return ptr;
}
inline void operator delete(void* ptr) noexcept
{
    free(ptr);
    std::cout << "[delete] Freed memory at " << ptr << '\n';
}
inline void operator delete[](void* ptr) noexcept
{
    free(ptr);
    std::cout << "[delete[]] Freed memory at " << ptr << '\n';
}
#endif
