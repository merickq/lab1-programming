#include <windows.h>

#include <algorithm>
#include <iostream>
#include <iterator>
#include <set>
#include <string>
#include <vector>

// Вспомогательная функция для вывода исходного вектора
void printVector(const std::string& title, const std::vector<int>& v) {
    std::cout << title << ": [";
    for (size_t i = 0; i < v.size(); ++i) {
        std::cout << v[i] << (i + 1 < v.size() ? ", " : "");
    }
    std::cout << "]\n";
}

// Вспомогательная функция для вывода множества с проверкой на пустоту
void printSet(const std::string& title, const std::set<int>& s) {
    std::cout << title << ": ";
    if (s.empty()) {
        std::cout << "(пусто)";
    } else {
        for (int x : s) {
            std::cout << x << " ";
        }
    }
    std::cout << "\n";
}

void analyzeLists(const std::vector<int>& list1, const std::vector<int>& list2,
                  const std::string& caseName) {
    std::cout << "=== " << caseName << " ===\n";

    // Вывод исходных списков
    printVector("Список 1", list1);
    printVector("Список 2", list2);

    // Перевод векторов в std::set автоматизирует сортировку и удаление дубликатов
    std::set<int> set1(list1.begin(), list1.end());
    std::set<int> set2(list2.begin(), list2.end());

    // Объединение (set1 U set2)
    std::set<int> unionSet;
    std::set_union(set1.begin(), set1.end(), set2.begin(), set2.end(),
                   std::inserter(unionSet, unionSet.begin()));

    // Пересечение (set1 ∩ set2)
    std::set<int> intersectionSet;
    std::set_intersection(set1.begin(), set1.end(), set2.begin(), set2.end(),
                          std::inserter(intersectionSet, intersectionSet.begin()));

    // Разность (set1 \ set2)
    std::set<int> differenceSet;
    std::set_difference(set1.begin(), set1.end(), set2.begin(), set2.end(),
                        std::inserter(differenceSet, differenceSet.begin()));

    printSet("Объединение", unionSet);
    printSet("Пересечение", intersectionSet);
    printSet("Разность (1 - 2)", differenceSet);
    std::cout << "\n";
}

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    // Основной пример
    std::vector<int> list1 = {1, 2, 3, 4, 5};
    std::vector<int> list2 = {4, 5, 6, 7, 8};
    analyzeLists(list1, list2, "Стандартный случай");

    // Краевой случай 1: непересекающиеся списки
    analyzeLists({1, 2}, {3, 4}, "Нет общих элементов");

    // Краевой случай 2: один из списков пуст
    analyzeLists({}, {10, 20}, "Первый список пуст");

    // Краевой случай 3: оба списка пусты
    analyzeLists({}, {}, "Оба списка пусты");

    std::cout << "Нажмите Enter для выхода...";
    std::cin.get();
    return 0;
}