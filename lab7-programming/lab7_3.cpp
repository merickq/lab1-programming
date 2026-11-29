#include <windows.h>

#include <cctype>
#include <iostream>
#include <string>

using namespace std;

// Функция шифрования и дешифрования шифром Цезаря
string caesarCipher(string text, int shift) {
    // Краевой случай: пустая строка
    if (text.empty()) {
        return "";
    }

    // Приводим любой сдвиг (даже отрицательный или > 26) к диапазону 0..25
    shift = (shift % 26 + 26) % 26;

    string result = text;
    for (int i = 0; i < result.length(); i++) {
        unsigned char c = result[i];
        if (isalpha(c)) {
            char base = isupper(c) ? 'A' : 'a';
            result[i] = (c - base + shift) % 26 + base;
        }
    }
    return result;
}

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    // Обычный тест
    string original = "Hello, World!";
    int shift = 3;
    string encrypted = caesarCipher(original, shift);
    string decrypted = caesarCipher(encrypted, -shift);

    cout << "Оригинал:     " << original << "\n";
    cout << "Зашифровано:  " << encrypted << "\n";
    cout << "Расшифровано: " << decrypted << "\n\n";

    // Краевые случаи
    cout << "Краевой случай 1 (сдвиг = 29, как +3): " << caesarCipher("Abc", 29) << "\n";
    cout << "Краевой случай 2 (отрицательный сдвиг -3): " << caesarCipher("Def", -3) << "\n";
    cout << "Краевой случай 3 (сдвиг = 0): " << caesarCipher("Test", 0) << "\n";
    cout << "Краевой случай 4 (пустая строка): \"" << caesarCipher("", 5) << "\"\n";

    cout << "\nНажмите Enter для выхода...";
    cin.get();
    return 0;
}