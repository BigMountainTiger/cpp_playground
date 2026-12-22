#include "../include/xsimd/xsimd.hpp"
#include <iostream>

namespace xs = xsimd;
using vector_type = std::vector<double, xs::aligned_allocator<double>>;

void print_float_simd_info() {
    using batch_type = xs::simd_type<float>;

    std::cout << "Float batch size (lanes): " << batch_type::size << '\n';
    std::cout << "Active arch: " << batch_type::arch_type::name() << '\n';

    // 3. Enforce SIMD at compile time (fails build if no SIMD flags are passed)
    static_assert(batch_type::size > 1, "xsimd fell back to scalar execution!");
    static_assert(!std::is_same_v<xs::default_arch, xs::unavailable>, "No SIMD arch detected!");
}

void print_double_simd_info() {
    using batch_type = xs::simd_type<double>;

    std::cout << "Double batch size (lanes): " << batch_type::size << '\n';
    std::cout << "Active arch: " << batch_type::arch_type::name() << '\n';

    // 3. Enforce SIMD at compile time (fails build if no SIMD flags are passed)
    static_assert(batch_type::size > 1, "xsimd fell back to scalar execution!");
    static_assert(!std::is_same_v<xs::default_arch, xs::unavailable>, "No SIMD arch detected!");
}

void sum(const vector_type& a, const vector_type& b, vector_type& res) {
    std::size_t size = a.size();
    constexpr std::size_t simd_size = xs::simd_type<double>::size;
    std::size_t vec_size = size - size % simd_size;

    for (std::size_t i = 0; i < vec_size; i += simd_size) {
        std::cout << "Processing SIMD chunk starting at index " << i << '\n';

        auto ba = xs::load_aligned(&a[i]);
        auto bb = xs::load_aligned(&b[i]);
        auto bres = (ba + bb);

        bres.store_aligned(&res[i]);
    }

    for (std::size_t i = vec_size; i < size; ++i) {
        res[i] = (a[i] + b[i]);
    }
}

int main() {
    // float batch size is 2x larger than double batch size
    print_float_simd_info();
    print_double_simd_info();

    // 1. It is possible to initialize an aligned vector from an unaligned std::vector
    // But is has the cost of copying the elements into the aligned vector
    std::vector<double> a_vector = {1.0, 2.0, 3.0, 4.0, 1.0, 2.0, 3.0, 4.0, 1.0, 2.0, 3.0, 4.0, 0.0};
    vector_type a = vector_type(a_vector.begin(), a_vector.end());

    // 2. Directly initialize an aligned vector with values is more efficient
    vector_type b = {5.0, 6.0, 7.0, 8.0, 5.0, 6.0, 7.0, 8.0, 5.0, 6.0, 7.0, 8.0, 0.0};

    vector_type result(a.size());

    sum(a, b, result);

    for (const auto& val : result) {
        std::cout << val << ' ';
    }
    std::cout << '\n';
    return 0;
}