#include "math_utils.h"
#include <cmath>

long long gcd(long long a, long long b) {
    a = std::abs(a);
    b = std::abs(b);
    // При a == 0 и b == 0 цикл не выполнится и вернётся 0 (без деления на ноль)
    while (b != 0) {
        long long temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

long long lcm(long long a, long long b) {
    if (a == 0 || b == 0) {
        return 0; // НОК с нулём равен 0
    }
    // Сначала делим на НОД, потом умножаем, чтобы снизить риск переполнения
    return std::abs(a / gcd(a, b)) * std::abs(b);
}

bool isPerfect(long long n) {
    if (n < 2) {
        return false; // Отрицательные числа, 0 и 1 не совершенные
    }
    long long sum = 1; // 1 всегда является делителем для n >= 2
    for (long long i = 2; i <= n / i; ++i) {
        if (n % i == 0) {
            sum += i;
            if (i != n / i) {
                sum += n / i; // Добавляем парный делитель
            }
        }
    }
    return sum == n;
}
