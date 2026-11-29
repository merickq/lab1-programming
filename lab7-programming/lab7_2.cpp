#include <windows.h>

#include <algorithm>
#include <cctype>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

// Функция проверки на палиндром
bool isPalindrome(string text, bool& isEmpty) {
    string cleaned = "";

    // Проходим по каждому символу строки
    for (int i = 0; i < text.length(); i++) {
        unsigned char c = text[i];
        // Если символ — буква или цифра, переводим в нижний регистр и добавляем
        if (isalnum(c)) {
            cleaned += tolower(c);
        }
    }

    // Краевой случай: после очистки строка оказалась пустой (например, были только знаки "!?.,")
    if (cleaned.empty()) {
        isEmpty = true;
        return false;
    }

    isEmpty = false;
    string reversed = cleaned;
    reverse(reversed.begin(), reversed.end());  // Переворачиваем строку

    return cleaned == reversed;
}

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    // Набор тестовых строк (включая краевые случаи)
    vector<string> tests = {
        "Madam, I'm Adam",
        "Hello, World!",
        "12321",
        "racecar",
        "a",       // Краевой случай: 1 символ
        "",        // Краевой случай: пустая строка
        ".,! - ?"  // Краевой случай: только знаки препинания
    };

    for (int i = 0; i < tests.size(); i++) {
        bool isEmpty = false;
        bool result = isPalindrome(tests[i], isEmpty);

        cout << "Строка: \"" << tests[i] << "\" -> ";
        if (isEmpty) {
            cout << "нельзя проверить (нет букв и цифр)\n";
        } else if (result) {
            cout << "палиндром\n";
        } else {
            cout << "не палиндром\n";
        }
    }

    cout << "\nНажмите Enter для выхода...";
    cin.get();
    return 0;
}