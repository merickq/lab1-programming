#include <iostream>
#include <windows.h>
#include "math_utils.h"

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    std::cout << "НОД(48, 18) = " << gcd(48, 18) << "\n";
    std::cout << "НОД(-48, 18) = " << gcd(-48, 18) << "\n";
    std::cout << "НОД(0, 0) = " << gcd(0, 0) << "\n";

    std::cout << "НОК(4, 6) = " << lcm(4, 6) << "\n";
    std::cout << "НОК(0, 5) = " << lcm(0, 5) << "\n";

    long long testNums[] = {-6, 0, 1, 6, 28, 12};
    for (long long num : testNums) {
        std::cout << "Число " << num
                  << (isPerfect(num) ? " — совершенное\n" : " — не совершенное\n");
    }

    std::cout << "\nНажмите Enter для выхода...";
    std::cin.get();
    return 0;
}
