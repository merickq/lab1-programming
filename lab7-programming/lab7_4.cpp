#include <windows.h>

#include <iostream>
#include <regex>
#include <string>

using namespace std;

// Проверка email
bool validateEmail(string email) {
    if (email.empty()) return false;
    regex pattern(R"(^[\w.+-]+@[\w-]+\.[\w.-]+$)");
    return regex_match(email, pattern);
}

// Проверка российского телефона
bool validatePhone(string phone) {
    if (phone.empty()) return false;
    regex pattern(R"(^\+?7[\s-]?\(?\d{3}\)?[\s-]?\d{3}[\s-]?\d{2}[\s-]?\d{2}$)");
    return regex_match(phone, pattern);
}

// Проверка URL
bool validateUrl(string url) {
    if (url.empty()) return false;
    regex pattern(R"(^https?://[\w.-]+\.[a-z]{2,}(/[\w./-]*)?$)");
    return regex_match(url, pattern);
}

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    cout << boolalpha;  // Выводить true/false вместо 1/0

    // Проверка правильных данных
    cout << "Email (ivan@example.com): " << validateEmail("ivan@example.com") << "\n";
    cout << "Phone (+7 (999) 123-45-67): " << validatePhone("+7 (999) 123-45-67") << "\n";
    cout << "URL (https://example.com): " << validateUrl("https://example.com") << "\n\n";

    // Проверка ошибочных и краевых случаев
    cout << "Email (invalid@): " << validateEmail("invalid@") << "\n";
    cout << "Email (пустая строка): " << validateEmail("") << "\n";
    cout << "Phone (12345): " << validatePhone("12345") << "\n";
    cout << "URL (not-a-url): " << validateUrl("not-a-url") << "\n";

    cout << "\nНажмите Enter для выхода...";
    cin.get();
    return 0;
}