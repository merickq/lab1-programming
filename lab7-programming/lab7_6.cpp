#include <windows.h>

#include <iostream>
#include <string>
#include <vector>

using namespace std;

// Функция разбиения текста на предложения
vector<string> splitSentences(string text) {
    vector<string> sentences;
    string current = "";

    for (int i = 0; i < text.length(); i++) {
        char c = text[i];

        // Пропускаем лишние пробелы в самом начале нового предложения
        if (current.empty() && (c == ' ' || c == '\t' || c == '\n')) {
            continue;
        }

        current += c;

        // Если встретили знак конца предложения
        if (c == '.' || c == '!' || c == '?') {
            // Если дальше идут ещё знаки (например, "..." или "?!"), добавляем и их
            while (i + 1 < text.length() &&
                   (text[i + 1] == '.' || text[i + 1] == '!' || text[i + 1] == '?')) {
                i++;
                current += text[i];
            }

            sentences.push_back(current);
            current = "";  // Очищаем для следующего предложения
        }
    }

    // Краевой случай: если в конце текста осталось предложение без точки
    if (!current.empty()) {
        sentences.push_back(current);
    }

    return sentences;
}

void testSplit(string text, string testName) {
    cout << "=== " << testName << " ===\n";
    cout << "Исходный текст: \"" << text << "\"\n";

    vector<string> result = splitSentences(text);

    if (result.empty()) {
        cout << "Предложений не найдено (текст пустой).\n\n";
        return;
    }

    cout << "Результат:\n";
    for (int i = 0; i < result.size(); i++) {
        cout << i + 1 << ") " << result[i] << "\n";
    }
    cout << "\n";
}

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    string text = "Привет, мир!   Как дела? Всё хорошо...   А тут нет точки в конце";
    testSplit(text, "Обычный текст");

    // Краевые случаи
    testSplit("", "Пустая строка");
    testSplit("     ", "Только пробелы");
    testSplit("Просто одно предложение без знаков", "Без знаков препинания");

    cout << "Нажмите Enter для выхода...";
    cin.get();
    return 0;
}