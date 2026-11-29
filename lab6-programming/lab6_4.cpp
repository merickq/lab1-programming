#include <windows.h>

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <string>
#include <tuple>
#include <vector>

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    // Вектор кортежей: (Имя, Возраст, Средний балл)
    std::vector<std::tuple<std::string, int, double>> students = {
        {"Иван", 25, 4.5}, {"Мария", 22, 4.8}, {"Пётр", 30, 4.2}, {"Анна", 20, 4.9}};

    // Краевой случай: пустой список студентов
    if (students.empty()) {
        std::cout << "Список студентов пуст. Невозможно выполнить расчёты.\n";
        std::cout << "\nНажмите Enter для выхода...";
        std::cin.get();
        return 0;
    }

    // Поиск самого старшего студента (сравнение по индексу 1 в кортеже)
    auto oldest = std::max_element(
        students.begin(), students.end(),
        [](const auto& a, const auto& b) { return std::get<1>(a) < std::get<1>(b); });
    std::cout << "Самый старший: " << std::get<0>(*oldest) << ", " << std::get<1>(*oldest)
              << " лет\n";

    // Поиск студента с самым высоким баллом (сравнение по индексу 2)
    auto best = std::max_element(
        students.begin(), students.end(),
        [](const auto& a, const auto& b) { return std::get<2>(a) < std::get<2>(b); });
    std::cout << "Лучший студент: " << std::get<0>(*best) << ", балл " << std::get<2>(*best)
              << "\n";

    // Вычисление среднего возраста
    int totalAge = std::accumulate(students.begin(), students.end(), 0,
                                   [](int sum, const auto& s) { return sum + std::get<1>(s); });
    std::cout << std::fixed << std::setprecision(1);
    std::cout << "Средний возраст: " << static_cast<double>(totalAge) / students.size() << " лет\n";

    // Сортировка по среднему баллу по убыванию
    std::sort(students.begin(), students.end(),
              [](const auto& a, const auto& b) { return std::get<2>(a) > std::get<2>(b); });

    std::cout << "\nСписок студентов по убыванию среднего балла:\n";
    // Структурное связывание (C++17) для распаковки кортежа
    for (const auto& [name, age, gpa] : students) {
        std::cout << name << " (возраст: " << age << "): " << gpa << "\n";
    }

    std::cout << "\nНажмите Enter для выхода...";
    std::cin.get();
    return 0;
}