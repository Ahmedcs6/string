
#include <iostream>
#include <string>
#include <chrono>
#include "string.h"

using namespace std;

constexpr size_t N = 1'000'00;

template<typename Func>
void benchmark(const string& name, Func f, size_t iterations) {
    auto start = chrono::high_resolution_clock::now();
    f();
    auto end = chrono::high_resolution_clock::now();
    chrono::duration<double, milli> elapsed = end - start;
    cout << name << ": " << elapsed.count() << " ms" << endl;
}

int main() {

    // benchmark للـ std::string append
    benchmark("std::string append", [&]() {
        std::string s;
        for (size_t i = 0; i < N; i++)
            s.append("abc");
    }, N);

    // benchmark للـ cu::string append
    benchmark("cu::string append", [&]() {
        cu::string s;
        for (size_t i = 0; i < N; i++)
            s.append("abc");
    }, N);

    // benchmark للـ std::string push_back
    benchmark("std::string push_back", [&]() {
        std::string s;
        for (size_t i = 0; i < N; i++)
            s.push_back('x');
    }, N);

    // benchmark للـ cu::string push_back
    benchmark("cu::string push_back", [&]() {
        cu::string s;
        for (size_t i = 0; i < N; i++)
            s.push_back('x');
    }, N);

    // benchmark للـ std::string resize
    benchmark("std::string resize", [&]() {
        std::string s("Hello");
        for (size_t i = 0; i < N; i++)
            s.resize((i % 100) + 1, '*');
    }, N);

    // benchmark للـ cu::string resize
    benchmark("cu::string resize", [&]() {
        cu::string s("Hello");
        for (size_t i = 0; i < N; i++)
            s.resize((i % 100) + 1, '*');
    }, N);

    return 0;
}
