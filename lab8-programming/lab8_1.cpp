#include <iostream>
#include <limits>
#include <windows.h>

// Ожидание нажатия Enter перед закрытием консоли (после ввода через std::cin)
void waitForEnter() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "\nНажмите Enter для выхода...";
    std::cin.get();
}

// Проверка простоты числа с обработкой краевых случаев
bool isPrime(long long n) {
    if (n < 2) {
        return false; // Отрицательные числа, 0 и 1 не являются простыми
    }
    if (n == 2) {
        return true; // 2 — единственное чётное простое число
    }
    if (n % 2 == 0) {
        return false; // Все остальные чётные числа составные
    }
    // Используем i <= n / i, чтобы избежать переполнения i * i
    for (long long i = 3; i <= n / i; i += 2) {
        if (n % i == 0) {
            return false;
        }
    }
    return true;
}

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    std::cout << "Простые числа от 1 до 20: ";
    for (long long num = 1; num <= 20; ++num) {
        if (isPrime(num)) {
            std::cout << num << " ";
        }
    }
    std::cout << "\n";

    long long userNum;
    std::cout << "Введите целое число для проверки: ";
    if (!(std::cin >> userNum)) {
        std::cout << "Ошибка: введено не целое число.\n";
        waitForEnter();
        return 1;
    }

    if (isPrime(userNum)) {
        std::cout << userNum << " — простое число.\n";
    } else {
        std::cout << userNum << " — не является простым числом.\n";
    }

    waitForEnter();
    return 0;
}
