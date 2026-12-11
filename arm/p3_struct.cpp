#include <iostream>
#include <cstddef>

struct Data {
    char c;
    int i;
    short s;
};

int main() {
    std::cout << "sizeof = " << sizeof(Data) << "\n";
    std::cout << "alignof = " << alignof(Data) << "\n";
    std::cout << "offset c = " << offsetof(Data, c) << "\n";
    std::cout << "offset i = " << offsetof(Data, i) << "\n";
    std::cout << "offset s = " << offsetof(Data, s) << "\n";
    return 0;
}
