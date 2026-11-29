#include <windows.h>

#include <iostream>
#include <stdexcept>
#include <vector>

// Шаблонный класс стека на базе динамического списка (std::vector)
template <typename T>
class Stack {
   private:
    std::vector<T> data;  // Внутреннее хранилище элементов

   public:
    // Добавление элемента на вершину стека
    void push(const T& value) {
        data.push_back(value);
        std::cout << "[push] Добавлен элемент: " << value << "\n";
    }

    // Проверка стека на пустоту
    bool isEmpty() const { return data.empty(); }

    // Получение текущего размера стека
    size_t size() const { return data.size(); }

    // Извлечение элемента с вершины стека (с обработкой пустого стека)
    T pop() {
        if (isEmpty()) {
            throw std::underflow_error(
                "Ошибка (pop): невозможно извлечь элемент из пустого стека!");
        }
        T topValue = data.back();
        data.pop_back();
        std::cout << "[pop]  Извлечён элемент: " << topValue << "\n";
        return topValue;
    }

    // Просмотр верхнего элемента без удаления (с обработкой пустого стека)
    T peek() const {
        if (isEmpty()) {
            throw std::underflow_error("Ошибка (peek): стек пуст!");
        }
        return data.back();
    }

    // Вывод текущего состояния стека от дна к вершине
    void print() const {
        std::cout << "Состояние стека (дно -> вершина): [";
        for (size_t i = 0; i < data.size(); ++i) {
            std::cout << data[i] << (i + 1 < data.size() ? ", " : "");
        }
        std::cout << "] (размер: " << size() << ")\n";
    }
};

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    Stack<int> stack;

    std::cout << "1. Проверка пустого стека:\n";
    stack.print();
    std::cout << "Стек пуст? " << (stack.isEmpty() ? "Да" : "Нет") << "\n\n";

    std::cout << "2. Краевой случай — попытка pop() и peek() на пустом стеке:\n";
    try {
        stack.pop();
    } catch (const std::underflow_error& e) {
        std::cout << e.what() << "\n";
    }
    try {
        stack.peek();
    } catch (const std::underflow_error& e) {
        std::cout << e.what() << "\n";
    }

    std::cout << "\n3. Добавление элементов (push):\n";
    stack.push(10);
    stack.push(20);
    stack.push(30);
    stack.print();
    std::cout << "Верхний элемент (peek): " << stack.peek() << "\n\n";

    std::cout << "4. Извлечение элементов (pop):\n";
    stack.pop();
    stack.print();
    stack.pop();
    stack.pop();
    stack.print();

    std::cout << "\n5. Повторная попытка pop() после полного опустошения:\n";
    try {
        stack.pop();
    } catch (const std::underflow_error& e) {
        std::cout << e.what() << "\n";
    }

    std::cout << "\nНажмите Enter для выхода...";
    std::cin.get();
    return 0;
}