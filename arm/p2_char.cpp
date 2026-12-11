#include <iostream>
#include <type_traits>

int main() {
    char c = 0xFF;
    std::cout << "char signed = " << std::is_signed<char>::value << "\n";
    std::cout << "c as int = " << (int)c << "\n";
    if (c > 0) {
        std::cout << "c > 0\n";
    } else {
        std::cout << "c <= 0\n";
    }
    return 0;
}
