#include <windows.h>

#include <iostream>
#include <sstream>
#include <string>

using namespace std;

// Функция для подсчёта слов в строке
int countWords(string text) {
    istringstream iss(text);  // Поток для чтения слов из строки
    string word;
    int count = 0;

    // Пока из строки считываются слова, увеличиваем счётчик
    while (iss >> word) {
        count++;
    }
    return count;
}

int main() {
    // Подключаем UTF-8, чтобы в консоли нормально отображался русский текст
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    // Проверяем краевые случаи
    string emptyText = "";
    string spacesText = "     ";
    string normalText = "   Привет,   мир!  Как   дела?  ";

    cout << "Тест 1 (пустая строка): \"" << emptyText << "\" -> слов: " << countWords(emptyText)
         << "\n";
    cout << "Тест 2 (только пробелы): \"" << spacesText << "\" -> слов: " << countWords(spacesText)
         << "\n";
    cout << "Тест 3 (много пробелов): \"" << normalText << "\" -> слов: " << countWords(normalText)
         << "\n\n";

    // Ввод строки с клавиатуры
    string userText;
    cout << "Введите свой текст: ";
    getline(cin, userText);

    int words = countWords(userText);
    if (words == 0) {
        cout << "Вы ввели пустую строку или одни пробелы. Слов: 0\n";
    } else {
        cout << "Исходный текст: \"" << userText << "\"\n";
        cout << "Количество слов: " << words << "\n";
    }

    cout << "\nНажмите Enter для выхода...";
    cin.get();
    return 0;
}