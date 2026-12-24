#include <iostream>
#include <string>
#include <map>
#include <sstream>
#include <cctype>
#include <windows.h>

// Очистка строки от знаков препинания и приведение латинских букв к нижнему регистру
std::string cleanText(const std::string& input) {
    std::string result;
    for (unsigned char ch : input) {
        if (ch < 128 && std::ispunct(ch)) {
            // Заменяем пунктуацию на пробел, чтобы слова не склеились
            result += ' ';
        } else if (ch < 128) {
            result += static_cast<char>(std::tolower(ch));
        } else {
            // Байты кириллицы (UTF-8) оставляем без изменений
            result += static_cast<char>(ch);
        }
    }
    return result;
}

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    std::string text = "Python это круто. Python прост. Python мощен!";
    std::string cleaned = cleanText(text);

    // Подсчёт частоты каждого слова с помощью std::map
    std::map<std::string, int> wordFreq;
    std::istringstream iss(cleaned);
    std::string word;
    while (iss >> word) {
        wordFreq[word]++;
    }

    if (wordFreq.empty()) {
        std::cout << "Текст пуст, слов не найдено.\n";
    } else {
        std::cout << "Словарь частот:\n";
        std::string mostCommon;
        int maxCount = 0;

        for (const auto& [w, count] : wordFreq) {
            std::cout << "  " << w << ": " << count << "\n";
            if (count > maxCount) {
                maxCount = count;
                mostCommon = w;
            }
        }
        std::cout << "\nСамое частое слово: " << mostCommon
                  << " (" << maxCount << " раз)\n";
    }

    std::cout << "\nНажмите Enter для выхода...";
    std::cin.get();
    return 0;
}
