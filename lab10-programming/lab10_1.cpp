#include <windows.h>

#include <fstream>
#include <iostream>
#include <string>

// Чтение текстового файла и вывод строк, содержащих слово "ERROR"
void filterErrors(const std::string& filename) {
    std::ifstream file(filename);

    // Проверка, удалось ли открыть файл
    if (!file.is_open()) {
        std::cerr << "Ошибка: файл \"" << filename << "\" не найден или недоступен!\n";
        return;
    }

    std::string line;
    int lineNum = 0;
    int foundCount = 0;

    while (std::getline(file, line)) {
        // Убираем возможный символ '\r' в конце строки (Windows CRLF)
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }

        lineNum++;
        if (line.find("ERROR") != std::string::npos) {
            std::cout << "Строка " << lineNum << ": " << line << "\n";
            foundCount++;
        }
    }

    // Обработка краевых случаев: пустой файл или отсутствие ошибок
    if (lineNum == 0) {
        std::cout << "Файл \"" << filename << "\" пуст.\n";
    } else if (foundCount == 0) {
        std::cout << "В файле \"" << filename << "\" строки со словом \"ERROR\" не найдены.\n";
    } else {
        std::cout << "\nНайдено строк с ERROR: " << foundCount << "\n";
    }

    file.close();
}

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    filterErrors("app.log");

    std::cout << "\nНажмите Enter для выхода...";
    std::cin.get();
    return 0;
}
