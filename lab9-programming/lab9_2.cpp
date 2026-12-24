#include <iostream>
#include <vector>
#include <set>
#include <string>
#include <windows.h>

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    // Исходный список IP-адресов из логов (с дубликатами)
    std::vector<std::string> ips = {
        "192.168.1.1", "10.0.0.5", "192.168.1.1",
        "172.16.0.1", "10.0.0.5", "8.8.8.8"
    };

    // std::set автоматически удаляет дубликаты и сортирует строки
    std::set<std::string> uniqueIps(ips.begin(), ips.end());

    if (uniqueIps.empty()) {
        std::cout << "Список IP-адресов пуст.\n";
    } else {
        std::cout << "Уникальные IP-адреса (отсортированы лексикографически):\n";
        for (const auto& ip : uniqueIps) {
            std::cout << "  " << ip << "\n";
        }
        std::cout << "Всего уникальных адресов: " << uniqueIps.size() << "\n";
    }

    std::cout << "\nНажмите Enter для выхода...";
    std::cin.get();
    return 0;
}
