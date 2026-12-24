#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <windows.h>
#include "number_utils.h"

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    std::vector<long long> testNumbers = {-5, 0, 1, 2, 6, 17, 28, 84};

    std::cout << std::left
              << std::setw(8) << "Число" << " | "
              << std::setw(10) << "Простое" << " | "
              << std::setw(12) << "Совершенное" << " | "
              << "Множители\n";
    std::cout << std::string(55, '-') << "\n";

    for (long long num : testNumbers) {
        std::vector<long long> factors = primeFactors(num);

        std::cout << std::left
                  << std::setw(8) << num << " | "
                  << std::setw(10) << (isPrime(num) ? "Да" : "Нет") << " | "
                  << std::setw(12) << (isPerfect(num) ? "Да" : "Нет") << " | ";

        if (factors.empty()) {
            std::cout << "нет";
        } else {
            for (size_t i = 0; i < factors.size(); ++i) {
                std::cout << factors[i] << (i + 1 < factors.size() ? " * " : "");
            }
        }
        std::cout << "\n";
    }

    std::cout << "\nНажмите Enter для выхода...";
    std::cin.get();
    return 0;
}
