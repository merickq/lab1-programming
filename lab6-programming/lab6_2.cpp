#include <windows.h>

#include <iostream>
#include <map>
#include <string>
#include <vector>

// Функция для вывода списка, поиска и отображения дубликатов с проверкой краевых случаев
void findDuplicates(const std::vector<int>& numbers, const std::string& label) {
    std::cout << "=== " << label << " ===\n";

    // Вывод исходного списка
    std::cout << "Исходный список: [";
    for (size_t i = 0; i < numbers.size(); ++i) {
        std::cout << numbers[i] << (i + 1 < numbers.size() ? ", " : "");
    }
    std::cout << "]\n";

    // Краевой случай: пустой список или список из 1 элемента
    if (numbers.size() < 2) {
        std::cout << "Список пуст или содержит меньше 2 элементов — дубликатов нет.\n\n";
        return;
    }

    // Подсчёт количества вхождений каждого элемента
    std::map<int, int> counts;
    for (int num : numbers) {
        counts[num]++;
    }

    std::vector<int> duplicates;
    for (const auto& [num, count] : counts) {
        if (count > 1) {
            duplicates.push_back(num);
        }
    }

    // Краевой случай: дубликаты не найдены
    if (duplicates.empty()) {
        std::cout << "Дубликаты не найдены.\n\n";
    } else {
        std::cout << "Найденные дубликаты: ";
        for (int dup : duplicates) {
            std::cout << dup << " ";
        }
        std::cout << "\n\n";
    }
}

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    // Основной тестовый набор
    std::vector<int> numbers = {1, 2, 3, 2, 4, 5, 1, 6, 3, 7};
    findDuplicates(numbers, "Основной список");

    // Краевые случаи
    std::vector<int> empty_list = {};
    findDuplicates(empty_list, "Пустой список");

    std::vector<int> unique_list = {10, 20, 30, 40};
    findDuplicates(unique_list, "Список без дубликатов");

    std::vector<int> all_same = {5, 5, 5, 5};
    findDuplicates(all_same, "Все элементы одинаковые");

    std::cout << "Нажмите Enter для выхода...";
    std::cin.get();
    return 0;
}