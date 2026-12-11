#include <iostream>
#include <cstddef>

int count_high(const char* a, std::size_t n) {
    int count = 0;
    for (std::size_t i = 0; i < n; ++i) {
        if (a[i] > 127) {
            ++count;
        }
    }
    return count;
}

int main() {
    char data[5] = {0x7F, (char)0x80, (char)0xFF, 'A', (char)200};

    for (int i = 0; i < 5; ++i) {
        std::cout << "data[" << i << "] = " << (int)(unsigned char)data[i] << "\n";
    }
    std::cout << "count > 127 = " << count_high(data, 5) << "\n";
    return 0;
}
