#include <windows.h>

#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <tuple>
#include <vector>

using namespace std;

// Простая функция для вывода ячейки с правильным выравниванием русских букв (UTF-8)
void printCell(string text, int width, bool alignRight) {
    int realLength = 0;
    // Считаем реальное количество символов (в UTF-8 дополнительные байты начинаются с 10xxxxxx)
    for (int i = 0; i < text.length(); i++) {
        unsigned char c = text[i];
        if ((c & 0xC0) != 0x80) {
            realLength++;
        }
    }

    int spaces = width - realLength;
    if (spaces < 0) spaces = 0;

    if (alignRight) {
        cout << string(spaces, ' ') << text;  // Сначала пробелы, потом текст (выравнивание вправо)
    } else {
        cout << text << string(spaces, ' ');  // Сначала текст, потом пробелы (выравнивание влево)
    }
}

void printTable(vector<tuple<string, int, double>> students) {
    // Краевой случай: пустой список студентов
    if (students.empty()) {
        cout << "Список студентов пуст! Нечего выводить.\n";
        return;
    }

    // Заголовок таблицы (ширина столбцов: 16, 10 и 10 символов)
    printCell("Имя", 16, false);
    printCell("Возраст", 10, true);
    printCell("Балл", 10, true);
    cout << "\n";
    cout << string(36, '-') << "\n";

    // Вывод строк с данными
    double totalGpa = 0;
    for (int i = 0; i < students.size(); i++) {
        string name = get<0>(students[i]);
        int age = get<1>(students[i]);
        double gpa = get<2>(students[i]);

        // Переводим дробный балл в строку с двумя знаками после запятой
        ostringstream ss;
        ss << fixed << setprecision(2) << gpa;

        printCell(name, 16, false);
        printCell(to_string(age), 10, true);
        printCell(ss.str(), 10, true);
        cout << "\n";

        totalGpa += gpa;
    }

    // Итоговая строка со средним баллом
    cout << string(36, '-') << "\n";
    double avgGpa = totalGpa / students.size();

    ostringstream avgStream;
    avgStream << fixed << setprecision(2) << avgGpa;

    printCell("Средний балл", 16, false);
    printCell("", 10, true);
    printCell(avgStream.str(), 10, true);
    cout << "\n";
}

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    vector<tuple<string, int, double>> students = {
        {"Иван", 25, 4.5}, {"Мария", 22, 4.85}, {"Пётр", 30, 4.2}, {"Анна", 20, 4.95}};

    printTable(students);

    cout << "\nПроверка краевого случая (пустой список):\n";
    vector<tuple<string, int, double>> emptyList;
    printTable(emptyList);

    cout << "\nНажмите Enter для выхода...";
    cin.get();
    return 0;
}