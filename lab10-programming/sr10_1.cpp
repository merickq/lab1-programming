#include <windows.h>

#include <fstream>
#include <iostream>
#include <string>

// Добавление заметки в конец файла notes.txt (режим добавления std::ios::app)
void appendNote(const std::string& filename, const std::string& text) {
    std::ofstream file(filename, std::ios::app);
    if (!file.is_open()) {
        std::cerr << "Ошибка: не удалось открыть файл \"" << filename << "\" для записи!\n";
        return;
    }
    file << text << "\n";
    file.close();
}

// Чтение файла и вывод всех сохранённых записей на экран
void readNotes(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Ошибка: файл \"" << filename << "\" не найден или недоступен!\n";
        return;
    }

    std::cout << "\n=== Все записи в файле " << filename << " ===\n";
    std::string line;
    int count = 0;
    while (std::getline(file, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        count++;
        std::cout << count << ". " << line << "\n";
    }

    if (count == 0) {
        std::cout << "(файл пуст)\n";
    }
    file.close();
}

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    const std::string filename = "notes.txt";
    std::cout << "Введите строки для сохранения в " << filename
              << " (пустая строка — завершить ввод):\n";

    std::string input;
    int added = 0;
    while (true) {
        std::cout << "> ";
        if (!std::getline(std::cin, input)) {
            break;
        }
        // Пустая строка завершает цикл ввода
        if (input.empty()) {
            break;
        }
        appendNote(filename, input);
        added++;
    }

    if (added == 0) {
        std::cout << "Новых записей не добавлено.\n";
    } else {
        std::cout << "Сохранено новых записей: " << added << "\n";
    }

    // Выводим все записи из файла
    readNotes(filename);

    std::cout << "\nНажмите Enter для выхода...";
    std::cin.get();
    return 0;
}
