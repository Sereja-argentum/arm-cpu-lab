#include <iostream>
#include <chrono>
#include <algorithm>
#include <arm_neon.h>

constexpr int N = 4;

__attribute__((noinline))
void add_cpp(const float* a, const float* b, float* result) {
    for (int i = 0; i < N; ++i) {
        result[i] = a[i] + b[i];
    }
}

__attribute__((noinline))
void add_neon(const float* a, const float* b, float* result) {
    float32x4_t va = vld1q_f32(a);
    float32x4_t vb = vld1q_f32(b);
    float32x4_t vres = vaddq_f32(va, vb);
    vst1q_f32(result, vres);
}

template <typename F>
double bench(F f, float* a, float* b, float* r, long iters) {
    volatile float sink = 0;
    float acc = 0;
    auto t0 = std::chrono::steady_clock::now();
    for (long i = 0; i < iters; ++i) {
        f(a, b, r);
        __asm__ volatile ("" ::: "memory");
        acc += r[0] + r[3];
    }
    auto t1 = std::chrono::steady_clock::now();
    sink = acc;
    (void)sink;
    return std::chrono::duration<double>(t1 - t0).count();
}

int main() {
    alignas(16) float a[N] = {1, 2, 3, 4};
    alignas(16) float b[N] = {5, 6, 7, 8};
    alignas(16) float r1[N] = {0};
    alignas(16) float r2[N] = {0};

    const long iters = 20000000;
    double best_cpp = 1e9;
    double best_neon = 1e9;

    for (int k = 0; k < 5; ++k) {
        best_cpp = std::min(best_cpp, bench(add_cpp, a, b, r1, iters));
        best_neon = std::min(best_neon, bench(add_neon, a, b, r2, iters));
    }

    add_cpp(a, b, r1);
    add_neon(a, b, r2);

    std::cout << "cpp time = " << best_cpp << " s\n";
    std::cout << "neon time = " << best_neon << " s\n";
    std::cout << "speedup = " << best_cpp / best_neon << "\n";
    std::cout << "cpp result = " << r1[0] << " " << r1[1] << " " << r1[2] << " " << r1[3] << "\n";
    std::cout << "neon result = " << r2[0] << " " << r2[1] << " " << r2[2] << " " << r2[3] << "\n";
    return 0;
}
