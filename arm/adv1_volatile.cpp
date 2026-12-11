#include <iostream>
#include <atomic>
#include <thread>

std::atomic<int> start_flag{0};
std::atomic<int> done{0};

volatile int vx = 0;
volatile int vy = 0;
int vr1 = 0;
int vr2 = 0;

std::atomic<int> ax{0};
std::atomic<int> ay{0};
int ar1 = 0;
int ar2 = 0;

bool run_volatile_once() {
    vx = 0;
    vy = 0;
    vr1 = 0;
    vr2 = 0;
    start_flag.store(0, std::memory_order_relaxed);
    done.store(0, std::memory_order_relaxed);

    std::thread t1([&] {
        while (start_flag.load(std::memory_order_acquire) == 0) {}
        vx = 1;
        vr1 = vy;
        done.fetch_add(1, std::memory_order_release);
    });
    std::thread t2([&] {
        while (start_flag.load(std::memory_order_acquire) == 0) {}
        vy = 1;
        vr2 = vx;
        done.fetch_add(1, std::memory_order_release);
    });

    start_flag.store(1, std::memory_order_release);
    while (done.load(std::memory_order_acquire) < 2) {}
    t1.join();
    t2.join();

    return vr1 == 0 && vr2 == 0;
}

bool run_atomic_once() {
    ax.store(0, std::memory_order_seq_cst);
    ay.store(0, std::memory_order_seq_cst);
    ar1 = 0;
    ar2 = 0;
    start_flag.store(0, std::memory_order_relaxed);
    done.store(0, std::memory_order_relaxed);

    std::thread t1([&] {
        while (start_flag.load(std::memory_order_acquire) == 0) {}
        ax.store(1);
        ar1 = ay.load();
        done.fetch_add(1, std::memory_order_release);
    });
    std::thread t2([&] {
        while (start_flag.load(std::memory_order_acquire) == 0) {}
        ay.store(1);
        ar2 = ax.load();
        done.fetch_add(1, std::memory_order_release);
    });

    start_flag.store(1, std::memory_order_release);
    while (done.load(std::memory_order_acquire) < 2) {}
    t1.join();
    t2.join();

    return ar1 == 0 && ar2 == 0;
}

extern "C" __attribute__((noinline))
int spin_volatile(volatile int* p) {
    int n = 0;
    while (*p == 0) {
        ++n;
    }
    return n;
}

extern "C" __attribute__((noinline))
int spin_atomic(std::atomic<int>* p) {
    int n = 0;
    while (p->load(std::memory_order_acquire) == 0) {
        ++n;
    }
    return n;
}

int main() {
    const int iters = 100000;
    int volatile_both_zero = 0;
    int atomic_both_zero = 0;

    for (int i = 0; i < iters; ++i) {
        if (run_volatile_once()) {
            ++volatile_both_zero;
        }
        if (run_atomic_once()) {
            ++atomic_both_zero;
        }
    }

    std::cout << "volatile both zero = " << volatile_both_zero << " / " << iters << "\n";
    std::cout << "atomic both zero = " << atomic_both_zero << " / " << iters << "\n";

    int v = 1;
    std::atomic<int> a{1};
    std::cout << "spin_volatile = " << spin_volatile(&v) << "\n";
    std::cout << "spin_atomic = " << spin_atomic(&a) << "\n";
    return 0;
}
