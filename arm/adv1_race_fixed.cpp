#include <iostream>
#include <atomic>
#include <thread>
#include <cassert>

struct Node { int x; };
std::atomic<Node*> node{nullptr};

void producer() {
    auto n = new Node();
    n->x = 42;
    node.store(n, std::memory_order_release);
}

void consumer() {
    Node* n = nullptr;
    while ((n = node.load(std::memory_order_acquire)) == nullptr) {}
    assert(n->x == 42);
}

int main() {
    for (int i = 0; i < 1000000; ++i) {
        node.store(nullptr, std::memory_order_relaxed);
        std::thread t1(producer), t2(consumer);
        t1.join(); t2.join();
        delete node.load();
    }
    std::cout << "all iterations passed" << std::endl;
    return 0;
}
