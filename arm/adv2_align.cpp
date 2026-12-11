#include <iostream>
#include <cstdint>
#include <cstring>

int main() {
    unsigned char buffer[10] = {0x78, 0x56, 0x34, 0x12};
    uint32_t* ptr = (uint32_t*)(buffer + 1);
    uint32_t value = *ptr;
    std::cout << std::hex << value << std::endl;

    uint32_t safe = 0;
    std::memcpy(&safe, buffer + 1, sizeof(safe));
    std::cout << "safe = " << safe << std::endl;
    return 0;
}
