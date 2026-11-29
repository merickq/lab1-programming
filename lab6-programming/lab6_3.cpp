#include <windows.h>

#include <iostream>
#include <vector>

// Функция безопасного транспонирования матрицы
bool transposeMatrix(const std::vector<std::vector<int>>& matrix,
                     std::vector<std::vector<int>>& result) {
    // Краевой случай 1: пустая матрица или пустая первая строка
    if (matrix.empty() || matrix[0].empty()) {
        std::cout << "Ошибка: матрица пуста.\n";
        return false;
    }

    size_t rows = matrix.size();
    size_t cols = matrix[0].size();

    // Краевой случай 2: проверка, что все строки имеют одинаковую длину
    for (size_t i = 1; i < rows; ++i) {
        if (matrix[i].size() != cols) {
            std::cout << "Ошибка: матрица не является прямоугольной (разная длина строк).\n";
            return false;
        }
    }

    // Создаём результирующую матрицу размером cols x rows
    result.assign(cols, std::vector<int>(rows));
    for (size_t i = 0; i < rows; ++i) {
        for (size_t j = 0; j < cols; ++j) {
            result[j][i] = matrix[i][j];
        }
    }
    return true;
}

void printMatrix(const std::vector<std::vector<int>>& matrix) {
    for (const auto& row : matrix) {
        for (int x : row) {
            std::cout << x << "\t";
        }
        std::cout << "\n";
    }
}

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    // Прямоугольная матрица 2x3 (проверяет корректную замену размерности на 3x2)
    std::vector<std::vector<int>> matrix = {{1, 2, 3}, {4, 5, 6}};

    std::cout << "Исходная матрица (2x3):\n";
    printMatrix(matrix);

    std::vector<std::vector<int>> transposed;
    if (transposeMatrix(matrix, transposed)) {
        std::cout << "\nТранспонированная матрица (3x2):\n";
        printMatrix(transposed);
    }

    // Проверка краевых случаев
    std::cout << "\nПроверка краевого случая (пустая матрица):\n";
    std::vector<std::vector<int>> empty_matrix;
    transposeMatrix(empty_matrix, transposed);

    std::cout << "\nПроверка краевого случая (рваная матрица):\n";
    std::vector<std::vector<int>> ragged_matrix = {{1, 2}, {3, 4, 5}};
    transposeMatrix(ragged_matrix, transposed);

    std::cout << "\nНажмите Enter для выхода...";
    std::cin.get();
    return 0;
}