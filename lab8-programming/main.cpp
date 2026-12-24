#include <iostream>
#include <limits>
#include <stdexcept>
#include <windows.h>
#include "geometry.h"
#include "power_utils.h"

// Очистка потока ввода после ошибки (если введены буквы вместо числа)
void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

// Ожидание нажатия Enter перед закрытием консоли
void waitForEnter() {
    clearInput();
    std::cout << "\nНажмите Enter для выхода...";
    std::cin.get();
}

// Вывод главного меню
void printMenu() {
    std::cout << "\n=== Меню ===\n";
    std::cout << "1. Площадь круга\n";
    std::cout << "2. Площадь прямоугольника\n";
    std::cout << "3. Площадь треугольника\n";
    std::cout << "4. Возведение в степень (рекурсия)\n";
    std::cout << "5. Сравнить скорость возведения в степень\n";
    std::cout << "0. Выход\n";
    std::cout << "Выберите пункт: ";
}

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    int choice = -1;
    while (choice != 0) {
        printMenu();
        if (!(std::cin >> choice)) {
            std::cout << "Ошибка: введите номер пункта (целое число).\n";
            clearInput();
            continue;
        }

        try {
            if (choice == 1) {
                double r;
                std::cout << "Введите радиус круга: ";
                if (!(std::cin >> r)) { clearInput(); throw std::invalid_argument("Некорректный ввод числа."); }
                std::cout << "Площадь круга: " << circleArea(r) << "\n";
            } else if (choice == 2) {
                double w, h;
                std::cout << "Введите ширину и высоту: ";
                if (!(std::cin >> w >> h)) { clearInput(); throw std::invalid_argument("Некорректный ввод чисел."); }
                std::cout << "Площадь прямоугольника: " << rectangleArea(w, h) << "\n";
            } else if (choice == 3) {
                double b, h;
                std::cout << "Введите основание и высоту: ";
                if (!(std::cin >> b >> h)) { clearInput(); throw std::invalid_argument("Некорректный ввод чисел."); }
                std::cout << "Площадь треугольника: " << triangleArea(b, h) << "\n";
            } else if (choice == 4) {
                double base;
                int exp;
                std::cout << "Введите основание и целую степень: ";
                if (!(std::cin >> base >> exp)) { clearInput(); throw std::invalid_argument("Некорректный ввод."); }
                std::cout << "Результат: " << powerRecursive(base, exp) << "\n";
            } else if (choice == 5) {
                double base;
                int exp;
                std::cout << "Введите основание и целую степень (например, 2 15): ";
                if (!(std::cin >> base >> exp)) { clearInput(); throw std::invalid_argument("Некорректный ввод."); }
                comparePowerPerformance(base, exp);
            } else if (choice == 0) {
                std::cout << "Выход из программы.\n";
            } else {
                std::cout << "Неверный пункт меню, выберите число от 0 до 5.\n";
            }
        } catch (const std::exception& e) {
            std::cout << "Ошибка: " << e.what() << "\n";
        }
    }

    waitForEnter();
    return 0;
}
