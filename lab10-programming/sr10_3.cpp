#include <windows.h>

#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <numeric>
#include <sstream>
#include <string>
#include <vector>

// Удаление лишних пробелов и переносов строк по краям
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

    const std::string filename = "student_grades.csv";
    std::ifstream file(filename);

    if (!file.is_open()) {
        std::cerr << "Ошибка: файл \"" << filename << "\" не найден!\n";
        std::cout << "\nНажмите Enter для выхода...";
        std::cin.get();
        return 1;
    }

    std::string line;
    // Пропускаем строку заголовка
    if (!std::getline(file, line)) {
        std::cout << "Ошибка: файл \"" << filename << "\" пуст.\n";
        std::cout << "\nНажмите Enter для выхода...";
        std::cin.get();
        return 1;
    }

    // Словарь: ФИО студента -> вектор его оценок
    std::map<std::string, std::vector<int>> studentGrades;
    int lineNum = 1;

    while (std::getline(file, line)) {
        lineNum++;
        line = trim(line);
        if (line.empty()) {
            continue;
        }

        // Парсим CSV-строку через std::stringstream и std::getline с разделителем ','
        std::stringstream ss(line);
        std::string name, subject, gradeStr;

        if (!std::getline(ss, name, ',') || !std::getline(ss, subject, ',') ||
            !std::getline(ss, gradeStr)) {
            std::cout << "Предупреждение (строка " << lineNum << "): неверный формат строки.\n";
            continue;
        }

        name = trim(name);
        subject = trim(subject);
        gradeStr = trim(gradeStr);

        if (name.empty() || subject.empty() || gradeStr.empty()) {
            std::cout << "Предупреждение (строка " << lineNum << "): пропущены пустые поля.\n";
            continue;
        }

        try {
            size_t pos = 0;
            int grade = std::stoi(gradeStr, &pos);
            if (pos != gradeStr.size() || grade < 1 || grade > 5) {
                std::cout << "Предупреждение (строка " << lineNum << "): некорректная оценка \""
                          << gradeStr << "\".\n";
                continue;
            }
            studentGrades[name].push_back(grade);
        } catch (const std::exception&) {
            std::cout << "Предупреждение (строка " << lineNum
                      << "): не удалось преобразовать оценку \"" << gradeStr << "\".\n";
        }
    }
    file.close();

    if (studentGrades.empty()) {
        std::cout << "Нет корректных данных для расчёта.\n";
    } else {
        std::cout << "\n=== Средний балл студентов ===\n";
        std::cout << std::fixed << std::setprecision(2);
        for (const auto& [name, grades] : studentGrades) {
            double sum = std::accumulate(grades.begin(), grades.end(), 0.0);
            double avg = sum / grades.size();
            std::cout << "  " << name << ": " << avg << " (оценок: " << grades.size() << ")\n";
        }
    }

    std::cout << "\nНажмите Enter для выхода...";
    std::cin.get();
    return 0;
}
