#include <iostream>
#include <string>
#include <climits>
#include <windows.h>

// Сумма цифр числа (long long защищает от переполнения при INT_MIN)
int sumDigits(long long n) {
    if (n < 0) {
        n = -n;
    }
    if (n < 10) {
        return static_cast<int>(n); // Базовый случай (включая 0)
    }
    return static_cast<int>(n % 10) + sumDigits(n / 10);
}

// Рекурсивный переворот строки (корректно работает с "" и длиной 1)
std::string reverseString(const std::string& s) {
    if (s.length() <= 1) {
        return s;
    }
    return reverseString(s.substr(1)) + s[0];
}

// Рекурсивная проверка палиндрома
bool isPalindrome(const std::string& s) {
    if (s.length() <= 1) {
        return true; // Пустая строка и 1 символ считаются палиндромом
    }
    if (s[0] != s.back()) {
        return false;
    }
    return isPalindrome(s.substr(1, s.length() - 2));
}

// Рекурсивный бинарный поиск с проверкой указателя, размера и границ
int binarySearch(const int arr[], int size, int target, int low, int high) {
    if (arr == nullptr || size <= 0) {
        return -1; // Пустой массив или нулевой указатель
    }
    if (low < 0) low = 0;
    if (high >= size) high = size - 1;
    if (low > high) {
        return -1; // Элемент не найден
    }

    int mid = low + (high - low) / 2; // Защита от переполнения (low + high)
    if (arr[mid] == target) {
        return mid;
    }
    if (arr[mid] < target) {
        return binarySearch(arr, size, target, mid + 1, high);
    }
    return binarySearch(arr, size, target, low, mid - 1);
}

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    std::cout << "sumDigits(12345) = " << sumDigits(12345) << "\n";
    std::cout << "sumDigits(0) = " << sumDigits(0) << "\n";
    std::cout << "sumDigits(-12345) = " << sumDigits(-12345) << "\n";
    std::cout << "sumDigits(INT_MIN) = " << sumDigits(INT_MIN) << "\n";

    std::cout << "reverseString(\"Python\") = \"" << reverseString("Python") << "\"\n";
    std::cout << "reverseString(\"\") = \"" << reverseString("") << "\"\n";

    std::cout << "isPalindrome(\"racecar\") = " << (isPalindrome("racecar") ? "Да" : "Нет") << "\n";
    std::cout << "isPalindrome(\"hello\") = " << (isPalindrome("hello") ? "Да" : "Нет") << "\n";
    std::cout << "isPalindrome(\"\") = " << (isPalindrome("") ? "Да" : "Нет") << "\n";
    std::cout << "isPalindrome(\"a\") = " << (isPalindrome("a") ? "Да" : "Нет") << "\n";

    int arr[] = {1, 2, 3, 4, 5};
    std::cout << "Поиск 3 в массиве: индекс " << binarySearch(arr, 5, 3, 0, 4) << "\n";
    std::cout << "Поиск 10 (нет в массиве): " << binarySearch(arr, 5, 10, 0, 4) << "\n";
    std::cout << "Поиск в пустом массиве: " << binarySearch(nullptr, 0, 3, 0, 0) << "\n";

    std::cout << "\nНажмите Enter для выхода...";
    std::cin.get();
    return 0;
}
