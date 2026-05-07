// runtime_baseline.cpp
//
// Measures the cost of constructing and accessing MyContainer without any
// reflect-cpp involvement.  Use this as the baseline to compare against
// bench_runtime_reflect.

#include "generated_types.hpp"
#include "propertiescontainer.h"

#include <chrono>
#include <cstdint>
#include <iostream>
#include <string>

int main(int argc, char **argv)
{
    // usage: bench_runtime_baseline [iterations]
    std::size_t iters = 200;
    if (argc >= 2)
    {
        iters = static_cast<std::size_t>(std::stoull(argv[1]));
        if (iters == 0)
            iters = 1;
    }

    // warm-up
    for (int i = 0; i < 5; ++i)
    {
        MyContainer1 c;
    }

    std::uint64_t total = 0;
    const auto t0 = std::chrono::steady_clock::now();
    for (std::size_t i = 0; i < iters; ++i)
    {
        MyContainer1 c;
        // Touch every property so the compiler cannot elide the construction.
        total += static_cast<std::uint64_t>(c.propSize());
    }
    const auto t1 = std::chrono::steady_clock::now();

    const auto ns = std::chrono::duration_cast<std::chrono::nanoseconds>(t1 - t0).count();
    const double ns_per_iter = static_cast<double>(ns) / static_cast<double>(iters);

    std::cout << "baseline_construct\n";
    std::cout << "generated_type_count=" << GENERATED_TYPE_COUNT << "\n";
    std::cout << "iterations=" << iters << "\n";
    std::cout << "total_ns=" << ns << "\n";
    std::cout << "ns_per_iter=" << ns_per_iter << "\n";
    std::cout << "total_accum=" << total << "\n";
    return 0;
}
