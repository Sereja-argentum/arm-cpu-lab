#include <iostream>
#include <cstdint>
#include <cstring>

int main() {
    unsigned char buffer[10] = {0};
    buffer[0] = 0x78;
    buffer[1] = 0x56;
    buffer[2] = 0x34;
    buffer[3] = 0x12;

    uint32_t* ptr = (uint32_t*)(buffer + 1);
    uint32_t value = *ptr;

    uint32_t safe = 0;
    std::memcpy(&safe, buffer + 1, sizeof(safe));

    std::cout << std::hex;
    std::cout << "unaligned read = " << value << "\n";
    std::cout << "memcpy read = " << safe << "\n";
    return 0;
}
