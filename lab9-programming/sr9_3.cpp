#include <iostream>
#include <vector>
#include <stdexcept>
#include <windows.h>

// Разбиение вектора на подсписки (вектор векторов) заданного размера
std::vector<std::vector<int>> splitIntoBatches(const std::vector<int>& data, size_t size) {
    if (size == 0) {
        throw std::invalid_argument("Размер батча должен быть больше нуля.");
    }

    std::vector<std::vector<int>> batches;
    for (size_t i = 0; i < data.size(); i += size) {
        size_t end = (i + size < data.size()) ? (i + size) : data.size();
        // Копируем срез от data[i] до data[end)
        batches.emplace_back(data.begin() + i, data.begin() + end);
    }
    return batches;
}

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    std::vector<int> numbers = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11};
    size_t batchSize = 3;

    try {
        auto batches = splitIntoBatches(numbers, batchSize);
        std::cout << "Разбиение на батчи по " << batchSize << " элемента:\n";
        for (const auto& batch : batches) {
            std::cout << "  [";
            for (size_t i = 0; i < batch.size(); ++i) {
                std::cout << batch[i] << (i + 1 < batch.size() ? ", " : "");
            }
            std::cout << "]\n";
        }
    } catch (const std::exception& e) {
        std::cout << "Ошибка: " << e.what() << "\n";
    }

    std::cout << "\nНажмите Enter для выхода...";
    std::cin.get();
    return 0;
}
