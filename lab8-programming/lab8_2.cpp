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

// Рекурсивный факториал (возвращает -1 при некорректном значении)
long long factorial(int n) {
    if (n < 0 || n > 20) {
        return -1; // Отрицательное число или переполнение long long (21! не помещается)
    }
    if (n <= 1) {
        return 1; // Базовый случай: 0! = 1 и 1! = 1
    }
    return n * factorial(n - 1);
}

// Итеративный факториал (возвращает -1 при некорректном значении)
long long factorialIter(int n) {
    if (n < 0 || n > 20) {
        return -1;
    }
    long long result = 1;
    for (int i = 2; i <= n; ++i) {
        result *= i;
    }
    return result;
}

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    int n;
    std::cout << "Введите целое число от 0 до 20: ";
    if (!(std::cin >> n)) {
        std::cout << "Ошибка: нужно ввести целое число.\n";
        waitForEnter();
        return 1;
    }

    if (n < 0) {
        std::cout << "Ошибка: факториал отрицательного числа не определён.\n";
        waitForEnter();
        return 1;
    }
    if (n > 20) {
        std::cout << "Ошибка: число слишком велико, произойдёт переполнение long long.\n";
        waitForEnter();
        return 1;
    }

    std::cout << n << "! (рекурсия) = " << factorial(n) << "\n";
    std::cout << n << "! (итерация) = " << factorialIter(n) << "\n";

    waitForEnter();
    return 0;
}
