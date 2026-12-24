#include <iostream>
#include <windows.h>

// Вывод первых n чисел Фибоначчи (аналог генератора через цикл)
void printFibonacci(int n) {
    if (n <= 0) {
        std::cout << "Количество чисел должно быть больше 0.\n";
        return;
    }
    if (n > 93) {
        std::cout << "Слишком большое n (произойдёт переполнение long long).\n";
        return;
    }

    long long a = 0;
    long long b = 1;
    for (int i = 0; i < n; ++i) {
        std::cout << a << (i + 1 < n ? " " : "");
        long long temp = a + b;
        a = b;
        b = temp;
    }
    std::cout << "\n";
}

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    std::cout << "Первые 10 чисел Фибоначчи:\n";
    printFibonacci(10);

    std::cout << "\nНажмите Enter для выхода...";
    std::cin.get();
    return 0;
}
