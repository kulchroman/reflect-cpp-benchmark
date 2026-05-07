#include "generated_types.hpp"
#include "reflectors.h"

#include "rfl/json/write.hpp"

#include <chrono>
#include <cstdint>
#include <iostream>
#include <string>

int main(int argc, char **argv)
{
    // usage: bench_runtime_reflect [iterations]
    std::size_t iters = 200;
    if (argc >= 2)
    {
        iters = static_cast<std::size_t>(std::stoull(argv[1]));
        if (iters == 0)
            iters = 1;
    }

    MyContainer1 c;

    // warm-up
    for (int i = 0; i < 5; ++i)
    {
        auto s = rfl::json::write(c);
    }

    std::uint64_t total_size = 0;
    const auto t0 = std::chrono::steady_clock::now();
    for (std::size_t i = 0; i < iters; ++i)
    {
        auto s = rfl::json::write(c);
        total_size += static_cast<std::uint64_t>(s.size());
    }
    const auto t1 = std::chrono::steady_clock::now();

    const auto ns = std::chrono::duration_cast<std::chrono::nanoseconds>(t1 - t0).count();
    const double ns_per_iter = static_cast<double>(ns) / static_cast<double>(iters);

    std::cout << "reflect_cpp_json_write\n";
    std::cout << "generated_type_count=" << GENERATED_TYPE_COUNT << "\n";
    std::cout << "iterations=" << iters << "\n";
    std::cout << "total_ns=" << ns << "\n";
    std::cout << "ns_per_iter=" << ns_per_iter << "\n";
    std::cout << "total_bytes=" << total_size << "\n";
    return 0;
}

