#include <iostream>

int faultyFunction(int a, int b) {
    int result = a + b;
}

int main() {
    int x = faultyFunction(5, 3);
    std::cout << "Результат: " << x << std::endl;
    return 0;
}
