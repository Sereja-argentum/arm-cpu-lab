#include <iostream>
#include <thread>

int data = 0;
bool ready = false;

void writer() {
    data = 100;
    ready = true;
}

void reader() {
    while (!ready);
    std::cout << data << std::endl;
}

int main() {
    std::thread t1(writer);
    std::thread t2(reader);
    t1.join();
    t2.join();
    return 0;
}
