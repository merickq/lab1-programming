#include <windows.h>

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <limits>
#include <numeric>
#include <random>
#include <unordered_set>
#include <vector>

int main() {
    // Настройка кодировки UTF-8 для корректного отображения кириллицы в консоли Windows
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    int n;
    std::cout << "Введите количество элементов N: ";

    // Обработка краевых случаев: некорректный ввод (не число) или N <= 0
    if (!(std::cin >> n) || n <= 0) {
        std::cout << "Ошибка: N должно быть целым положительным числом.\n";
        std::cin.clear();
        std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
        std::cout << "\nНажмите Enter для выхода...";
        std::cin.get();
        return 1;
    }

    // Очистка буфера после ввода числа для корректного ожидания Enter в конце
    std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');

    // Генерация N случайных чисел в диапазоне от 1 до 100
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(1, 100);

    std::vector<int> numbers(n);
    for (int& x : numbers) {
        x = dist(gen);
    }

    // Вывод исходного списка
    std::cout << "Исходный список: ";
    for (int x : numbers) std::cout << x << " ";
    std::cout << "\n";

    // Подсчёт суммы (используем long long для защиты от переполнения)
    long long sum = std::accumulate(numbers.begin(), numbers.end(), 0LL);
    auto min_it = std::min_element(numbers.begin(), numbers.end());
    auto max_it = std::max_element(numbers.begin(), numbers.end());

    std::cout << "Сумма: " << sum << "\n";
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Среднее: " << static_cast<double>(sum) / n << "\n";
    std::cout << "Минимум: " << *min_it << "\n";
    std::cout << "Максимум: " << *max_it << "\n";

    // Удаление дубликатов с сохранением исходного порядка элементов
    std::vector<int> unique_original_order;
    std::unordered_set<int> seen;
    for (int x : numbers) {
        if (seen.insert(x).second) {
            unique_original_order.push_back(x);
        }
    }

    // Сортировка исходного вектора по возрастанию
    std::sort(numbers.begin(), numbers.end());
    std::cout << "Отсортированный список: ";
    for (int x : numbers) std::cout << x << " ";
    std::cout << "\n";

    // Вывод списка без дубликатов
    std::cout << "Без дубликатов (в исходном порядке): ";
    for (int x : unique_original_order) std::cout << x << " ";
    std::cout << "\n";

    std::cout << "\nНажмите Enter для выхода...";
    std::cin.get();
    return 0;
}