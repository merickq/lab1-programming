#include <iostream>
#include <string>
#include <sstream>
#include <unordered_set>
#include <set>
#include <cctype>
#include <windows.h>

// Разбиение текста на множество уникальных слов (без пунктуации)
std::unordered_set<std::string> extractWords(const std::string& text) {
    std::string cleaned;
    for (unsigned char ch : text) {
        if (ch < 128 && std::ispunct(ch)) {
            cleaned += ' ';
        } else if (ch < 128) {
            cleaned += static_cast<char>(std::tolower(ch));
        } else {
            cleaned += static_cast<char>(ch);
        }
    }

    std::unordered_set<std::string> words;
    std::istringstream iss(cleaned);
    std::string word;
    while (iss >> word) {
        words.insert(word);
    }
    return words;
}

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    std::string text1 = "C++ и Python — популярные языки программирования для студентов.";
    std::string text2 = "Многие студенты изучают Python и основы программирования на первом курсе.";

    std::unordered_set<std::string> words1 = extractWords(text1);
    std::unordered_set<std::string> words2 = extractWords(text2);

    // Находим пересечение двух множеств (складываем в std::set для красивого отсортированного вывода)
    std::set<std::string> commonWords;
    for (const auto& word : words1) {
        if (words2.count(word) > 0) {
            commonWords.insert(word);
        }
    }

    std::cout << "Общие слова в обоих текстах:\n";
    if (commonWords.empty()) {
        std::cout << "  Общих слов не найдено.\n";
    } else {
        for (const auto& word : commonWords) {
            std::cout << "  - " << word << "\n";
        }
    }

    std::cout << "\nНажмите Enter для выхода...";
    std::cin.get();
    return 0;
}
