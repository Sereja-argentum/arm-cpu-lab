#include <iostream>
#include <cstdint>
#include <cstring>
#include <limits>
#include <cmath>

void test(std::uint32_t bits) {
    float f = 0.0f;
    std::memcpy(&f, &bits, sizeof(f));
    volatile float loaded = f;
    std::cout << std::hex << bits << std::dec << " -> " << loaded;
    if (std::isnan(loaded)) {
        std::cout << " (nan)";
    }
    std::cout << "\n";
}

int main() {
    test(0x00000000);
    test(0x3F800000);
    test(0x7F7FFFFF);
    test(0x7F800000);
    test(0xFF800000);
    test(0x7F800001);
    test(0x7FC00000);
    test(0xFFFFFFFF);
    std::cout << "done" << std::endl;
    return 0;
}
