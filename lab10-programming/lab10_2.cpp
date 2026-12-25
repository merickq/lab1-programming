#include <windows.h>

#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <sstream>
#include <string>
#include <vector>

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    const std::string filename = "numbers.txt";
    std::ifstream file(filename);

    if (!file.is_open()) {
        std::cerr << "Ошибка: файл \"" << filename << "\" не найден или недоступен!\n";
        std::cout << "\nНажмите Enter для выхода...";
        std::cin.get();
        return 1;
    }

    std::vector<double> numbers;
    std::string line;
    int lineNum = 0;

    // Читаем файл построчно, чтобы пропускать некорректные строки, а не останавливаться на них
    while (std::getline(file, line)) {
        lineNum++;
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }

        std::istringstream iss(line);
        double num;
        char extra;

        // Пустая строка — просто пропускаем
        if (line.find_first_not_of(" \t") == std::string::npos) {
            continue;
        }

        // Проверяем, что в строке ровно одно корректное число без лишних символов
        if ((iss >> num) && !(iss >> extra)) {
            numbers.push_back(num);
        } else {
            std::cout << "Предупреждение (строка " << lineNum
                      << "): пропущено некорректное значение \"" << line << "\"\n";
        }
    }
    file.close();

    // Краевой случай: нет корректных чисел (защита от деления на ноль)
    if (numbers.empty()) {
        std::cout << "Ошибка: в файле \"" << filename << "\" нет корректных чисел.\n";
    } else {
        double sum = std::accumulate(numbers.begin(), numbers.end(), 0.0);
        double avg = sum / numbers.size();
        double maxVal = *std::max_element(numbers.begin(), numbers.end());
        double minVal = *std::min_element(numbers.begin(), numbers.end());

        std::cout << std::fixed << std::setprecision(2);
        std::cout << "\nОбработано чисел: " << numbers.size() << "\n";
        std::cout << "Сумма: " << sum << "\n";
        std::cout << "Среднее: " << avg << "\n";
        std::cout << "Максимум: " << maxVal << "\n";
        std::cout << "Минимум: " << minVal << "\n";
    }

    std::cout << "\nНажмите Enter для выхода...";
    std::cin.get();
    return 0;
}
