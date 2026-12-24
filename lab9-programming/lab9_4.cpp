#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <algorithm>
#include <cctype>
#include <windows.h>

// Группировка анаграмм с использованием std::map
std::map<std::string, std::vector<std::string>> groupAnagrams(const std::vector<std::string>& words) {
    std::map<std::string, std::vector<std::string>> groups;

    for (const std::string& word : words) {
        // Формируем ключ: приводим слово к нижнему регистру и сортируем символы
        std::string key = word;
        std::transform(key.begin(), key.end(), key.begin(),
                       [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
        std::sort(key.begin(), key.end());

        // Добавляем исходное слово в соответствующую группу
        groups[key].push_back(word);
    }
    return groups;
}

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    std::vector<std::string> words = {"eat", "tea", "tan", "ate", "nat", "bat"};
    auto grouped = groupAnagrams(words);

    std::cout << "Группы анаграмм:\n";
    for (const auto& [key, group] : grouped) {
        std::cout << "  [";
        for (size_t i = 0; i < group.size(); ++i) {
            std::cout << "\"" << group[i] << "\"" << (i + 1 < group.size() ? ", " : "");
        }
        std::cout << "]\n";
    }

    std::cout << "\nНажмите Enter для выхода...";
    std::cin.get();
    return 0;
}
