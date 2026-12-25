#include <windows.h>

#include <fstream>
#include <iostream>
#include <string>

// Фильтр лог-файла: сохраняет в новый файл только строки со словом "ERROR"
int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    const std::string inputFilename = "app.log";
    const std::string outputFilename = "errors.log";

    std::ifstream inFile(inputFilename);
    if (!inFile.is_open()) {
        std::cerr << "Ошибка: входной файл \"" << inputFilename << "\" не найден!\n";
        std::cout << "\nНажмите Enter для выхода...";
        std::cin.get();
        return 1;
    }

    std::ofstream outFile(outputFilename);
    if (!outFile.is_open()) {
        std::cerr << "Ошибка: не удалось создать выходной файл \"" << outputFilename << "\"!\n";
        inFile.close();
        std::cout << "\nНажмите Enter для выхода...";
        std::cin.get();
        return 1;
    }

    std::string line;
    int totalLines = 0;
    int errorLines = 0;

    while (std::getline(inFile, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        totalLines++;
        if (line.find("ERROR") != std::string::npos) {
            outFile << line << "\n";
            errorLines++;
        }
    }

    inFile.close();
    outFile.close();

    if (totalLines == 0) {
        std::cout << "Входной файл \"" << inputFilename << "\" пуст.\n";
    } else if (errorLines == 0) {
        std::cout << "Строк со словом \"ERROR\" не найдено. Файл \"" << outputFilename
                  << "\" пуст.\n";
    } else {
        std::cout << "Обработано строк: " << totalLines << "\n";
        std::cout << "Записано строк с ERROR в \"" << outputFilename << "\": " << errorLines
                  << "\n";
    }

    std::cout << "\nНажмите Enter для выхода...";
    std::cin.get();
    return 0;
}
