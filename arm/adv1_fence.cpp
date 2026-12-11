#include <iostream>
#include <atomic>
#include <thread>

std::atomic<int> data{0};
std::atomic<bool> flag{false};
std::atomic<int> bad{0};

extern "C" __attribute__((noinline))
void writer_fence() {
    data.store(42, std::memory_order_relaxed);
    std::atomic_thread_fence(std::memory_order_release);
    flag.store(true, std::memory_order_relaxed);
}

extern "C" __attribute__((noinline))
void reader_fence() {
    while (!flag.load(std::memory_order_relaxed)) {}
    std::atomic_thread_fence(std::memory_order_acquire);
    if (data.load(std::memory_order_relaxed) != 42) {
        bad.fetch_add(1, std::memory_order_relaxed);
    }
}

extern "C" __attribute__((noinline))
void writer_ra() {
    data.store(42, std::memory_order_relaxed);
    flag.store(true, std::memory_order_release);
}

extern "C" __attribute__((noinline))
void reader_ra() {
    while (!flag.load(std::memory_order_acquire)) {}
    if (data.load(std::memory_order_relaxed) != 42) {
        bad.fetch_add(1, std::memory_order_relaxed);
    }
}

int main() {
    for (int i = 0; i < 20000; ++i) {
        data.store(0, std::memory_order_relaxed);
        flag.store(false, std::memory_order_relaxed);
        std::thread t1(writer_fence), t2(reader_fence);
        t1.join(); t2.join();

        data.store(0, std::memory_order_relaxed);
        flag.store(false, std::memory_order_relaxed);
        std::thread t3(writer_ra), t4(reader_ra);
        t3.join(); t4.join();
    }
    std::cout << "bad values = " << bad.load() << std::endl;
    return 0;
}
