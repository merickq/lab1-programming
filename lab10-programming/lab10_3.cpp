#include <windows.h>

#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

// Удаление пробелов в начале и конце строки
std::string trim(const std::string& s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) {
        return "";
    }
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    const std::string filename = "grades.csv";
    std::ifstream file(filename);

    if (!file.is_open()) {
        std::cerr << "Ошибка: файл \"" << filename << "\" не найден или недоступен!\n";
        std::cout << "\nНажмите Enter для выхода...";
        std::cin.get();
        return 1;
    }

    std::string line;
    // Читаем заголовок CSV-файла
    if (!std::getline(file, line)) {
        std::cout << "Ошибка: файл \"" << filename << "\" пуст.\n";
        std::cout << "\nНажмите Enter для выхода...";
        std::cin.get();
        return 1;
    }

    int totalStudents = 0;
    int sumGrades = 0;
    std::vector<std::string> excellentStudents;
    int lineNum = 1;

    while (std::getline(file, line)) {
        lineNum++;
        line = trim(line);
        if (line.empty()) {
            continue;
        }

        // Разбиваем строку по запятой на ФИО и оценку
        size_t commaPos = line.find(',');
        if (commaPos == std::string::npos) {
            std::cout << "Предупреждение (строка " << lineNum
                      << "): пропущена строка без запятой.\n";
            continue;
        }

        std::string name = trim(line.substr(0, commaPos));
        std::string gradeStr = trim(line.substr(commaPos + 1));

        if (name.empty() || gradeStr.empty()) {
            std::cout << "Предупреждение (строка " << lineNum << "): пропущена неполная запись.\n";
            continue;
        }

        try {
            size_t pos = 0;
            int grade = std::stoi(gradeStr, &pos);
            if (pos != gradeStr.size() || grade < 1 || grade > 5) {
                std::cout << "Предупреждение (строка " << lineNum << "): некорректная оценка \""
                          << gradeStr << "\" для " << name << ".\n";
                continue;
            }

            totalStudents++;
            sumGrades += grade;
            if (grade == 5) {
                excellentStudents.push_back(name);
            }
        } catch (const std::exception&) {
            std::cout << "Предупреждение (строка " << lineNum
                      << "): не удалось распознать оценку \"" << gradeStr << "\".\n";
        }
    }
    file.close();

    if (totalStudents == 0) {
        std::cout << "Нет корректных записей об оценках для анализа.\n";
    } else {
        double avgScore = static_cast<double>(sumGrades) / totalStudents;
        std::cout << "\n=== Журнал успеваемости ===\n";
        std::cout << "Всего студентов (корректных записей): " << totalStudents << "\n";
        std::cout << std::fixed << std::setprecision(2);
        std::cout << "Средний балл группы: " << avgScore << "\n";
        std::cout << "Отличники (оценка 5):\n";
        if (excellentStudents.empty()) {
            std::cout << "  Отличников нет.\n";
        } else {
            for (const auto& student : excellentStudents) {
                std::cout << "  - " << student << "\n";
            }
        }
    }

    std::cout << "\nНажмите Enter для выхода...";
    std::cin.get();
    return 0;
}
