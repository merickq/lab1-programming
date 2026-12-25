#include <windows.h>

#include <fstream>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <random>
#include <vector>

// Генерация файла со случайными целыми числами
bool createRandomNumbersFile(const std::string& filename, int count) {
    if (count <= 0) {
        std::cerr << "Ошибка: количество чисел должно быть больше нуля.\n";
        return false;
    }

    std::ofstream outFile(filename);
    if (!outFile.is_open()) {
        std::cerr << "Ошибка: не удалось создать файл \"" << filename << "\"!\n";
        return false;
    }

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dist(1, 100);

    for (int i = 0; i < count; ++i) {
        outFile << dist(gen) << "\n";
    }
    outFile.close();
    return true;
}

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    const std::string inputFilename = "random_numbers.txt";
    const std::string outputFilename = "result.txt";
    const int numbersCount = 10;

    // 1. Создаём файл со случайными числами
    if (!createRandomNumbersFile(inputFilename, numbersCount)) {
        std::cout << "\nНажмите Enter для выхода...";
        std::cin.get();
        return 1;
    }
    std::cout << "Создан файл \"" << inputFilename << "\" (" << numbersCount
              << " случайных чисел).\n";

    // 2. Читаем числа из файла
    std::ifstream inFile(inputFilename);
    if (!inFile.is_open()) {
        std::cerr << "Ошибка: не удалось открыть файл \"" << inputFilename << "\" для чтения!\n";
        std::cout << "\nНажмите Enter для выхода...";
        std::cin.get();
        return 1;
    }

    std::vector<double> numbers;
    double value;
    while (inFile >> value) {
        numbers.push_back(value);
    }
    inFile.close();

    if (numbers.empty()) {
        std::cerr << "Ошибка: файл пуст или не содержит корректных чисел.\n";
        std::cout << "\nНажмите Enter для выхода...";
        std::cin.get();
        return 1;
    }

    // 3. Считаем сумму и среднее арифметическое
    double sum = std::accumulate(numbers.begin(), numbers.end(), 0.0);
    double average = sum / numbers.size();

    // 4. Записываем результат в result.txt
    std::ofstream resFile(outputFilename);
    if (!resFile.is_open()) {
        std::cerr << "Ошибка: не удалось создать файл \"" << outputFilename << "\"!\n";
        std::cout << "\nНажмите Enter для выхода...";
        std::cin.get();
        return 1;
    }

    resFile << std::fixed << std::setprecision(2);
    resFile << "Количество чисел: " << numbers.size() << "\n";
    resFile << "Сумма: " << sum << "\n";
    resFile << "Среднее арифметическое: " << average << "\n";
    resFile.close();

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Сумма: " << sum << "\n";
    std::cout << "Среднее арифметическое: " << average << "\n";
    std::cout << "Результат успешно записан в \"" << outputFilename << "\".\n";

    std::cout << "\nНажмите Enter для выхода...";
    std::cin.get();
    return 0;
}
