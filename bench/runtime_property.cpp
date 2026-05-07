// runtime_property.cpp
//
// Measures the per-operation cost of Property<T>:
//   - setValue  (with a register pre-set so the write is not a no-op)
//   - value()   (read-back)
//   - isValid() / state()
//
// This isolates the Property machinery from the full-container and
// serialisation overhead measured by the other two benchmarks.

#include "property.h"
#include "propertyentity.h"

#include <chrono>
#include <cstdint>
#include <iostream>
#include <string>

#ifndef GENERATED_TYPE_COUNT
#define GENERATED_TYPE_COUNT 0
#endif

static inline void do_not_optimize(std::uint64_t v)
{
    asm volatile("" : : "r,m"(v) : "memory");
}

// ── helpers ──────────────────────────────────────────────────────────────────

// Run one named benchmark and print its result.
template <typename Fn>
static void run(const char *name, std::size_t iters, Fn &&fn)
{
    // warm-up
    for (int i = 0; i < 5; ++i)
        fn();

    const auto t0 = std::chrono::steady_clock::now();
    for (std::size_t i = 0; i < iters; ++i)
        fn();
    const auto t1 = std::chrono::steady_clock::now();

    const auto ns = std::chrono::duration_cast<std::chrono::nanoseconds>(t1 - t0).count();
    const double ns_per_iter = static_cast<double>(ns) / static_cast<double>(iters);

    std::cout << name << "\n";
    std::cout << "iterations=" << iters << "\n";
    std::cout << "total_ns=" << ns << "\n";
    std::cout << "ns_per_iter=" << ns_per_iter << "\n";
}

// ── main ─────────────────────────────────────────────────────────────────────

int main(int argc, char **argv)
{
    // usage: bench_runtime_property [iterations]
    std::size_t iters = 500'000;
    if (argc >= 2)
    {
        iters = static_cast<std::size_t>(std::stoull(argv[1]));
        if (iters == 0)
            iters = 1;
    }

    std::cout << "property_benchmarks\n";
    std::cout << "generated_type_count=" << GENERATED_TYPE_COUNT << "\n";
    std::cout << "iterations=" << iters << "\n\n";

    // ── 1. setValue (int) ────────────────────────────────────────────────────
    {
        Property<int> p;
        p.setRegister(1); // arm the property so setValue is not a no-op
        std::uint64_t sink = 0;

        run("property_int_set_value", iters, [&]() {
            p.setValue(42);
            sink += static_cast<std::uint64_t>(p.value());
            do_not_optimize(sink);
        });
        std::cout << "\n";
    }

    // ── 2. value() read-back (int) ───────────────────────────────────────────
    {
        Property<int> p;
        p.setRegister(1);
        p.setValue(7);
        std::uint64_t sink = 0;

        run("property_int_value_read", iters, [&]() {
            sink += static_cast<std::uint64_t>(p.value());
            do_not_optimize(sink);
        });
        std::cout << "\n";
    }

    // ── 3. isValid() ─────────────────────────────────────────────────────────
    {
        Property<int> p;
        p.setRegister(1);
        p.setValue(1);
        std::uint64_t sink = 0;

        run("property_int_is_valid", iters, [&]() {
            sink += static_cast<std::uint64_t>(p.isValid());
            do_not_optimize(sink);
        });
        std::cout << "\n";
    }

    // ── 4. setValue (std::string) ────────────────────────────────────────────
    {
        Property<std::string> p;
        p.setRegister(1);
        std::uint64_t sink = 0;
        const std::string val = "benchmark_string_value";

        run("property_string_set_value", iters, [&]() {
            p.setValue(val);
            sink += static_cast<std::uint64_t>(p.value().size());
            do_not_optimize(sink);
        });
        std::cout << "\n";
    }

    // ── 5. copy construction ─────────────────────────────────────────────────
    {
        Property<int> src;
        src.setRegister(1);
        src.setValue(99);
        std::uint64_t sink = 0;

        run("property_int_copy_construct", iters, [&]() {
            Property<int> copy(src);
            sink += static_cast<std::uint64_t>(copy.value());
            do_not_optimize(sink);
        });
        std::cout << "\n";
    }

    return 0;
}
