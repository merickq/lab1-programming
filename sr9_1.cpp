#include <iostream>
#include <map>
#include <string>
#include <windows.h>

// Добавление товара в инвентарь (или увеличение количества, если товар уже есть)
void addItem(std::map<std::string, int>& inventory, const std::string& name, int count) {
    if (name.empty() || count <= 0) {
        std::cout << "Ошибка: некорректное название или количество товара.\n";
        return;
    }
    inventory[name] += count;
    std::cout << "Добавлено: " << name << " (+" << count << " шт.)\n";
}

// Обновление количества товара
void updateItem(std::map<std::string, int>& inventory, const std::string& name, int newCount) {
    auto it = inventory.find(name);
    if (it == inventory.end()) {
        std::cout << "Ошибка: товар \"" << name << "\" не найден.\n";
        return;
    }
    if (newCount < 0) {
        std::cout << "Ошибка: количество не может быть отрицательным.\n";
        return;
    }
    if (newCount == 0) {
        inventory.erase(it); // Если количество стало 0, удаляем товар
        std::cout << "Товар \"" << name << "\" удалён (количество стало 0).\n";
    } else {
        it->second = newCount;
        std::cout << "Обновлено: " << name << " -> " << newCount << " шт.\n";
    }
}

// Удаление товара из инвентаря
void removeItem(std::map<std::string, int>& inventory, const std::string& name) {
    if (inventory.erase(name) > 0) {
        std::cout << "Удалён товар: " << name << "\n";
    } else {
        std::cout << "Ошибка: товар \"" << name << "\" отсутствует в инвентаре.\n";
    }
}

// Вывод содержимого инвентаря
void printInventory(const std::map<std::string, int>& inventory) {
    std::cout << "\n--- Текущий инвентарь ---\n";
    if (inventory.empty()) {
        std::cout << "(пусто)\n";
        return;
    }
    for (const auto& [name, count] : inventory) {
        std::cout << "  " << name << ": " << count << " шт.\n";
    }
}

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    std::map<std::string, int> inventory;

    addItem(inventory, "Яблоки", 10);
    addItem(inventory, "Хлеб", 5);
    addItem(inventory, "Молоко", 3);
    addItem(inventory, "Яблоки", 4); // Увеличится до 14
    printInventory(inventory);

    std::cout << "\n";
    updateItem(inventory, "Хлеб", 8);
    removeItem(inventory, "Молоко");
    removeItem(inventory, "Сыр"); // Проверка краевого случая (нет в словаре)
    printInventory(inventory);

    std::cout << "\nНажмите Enter для выхода...";
    std::cin.get();
    return 0;
}
