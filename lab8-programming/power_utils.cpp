#include "power_utils.h"
#include <iostream>
#include <cmath>
#include <chrono>
#include <stdexcept>

double powerRecursive(double base, int exp) {
    if (base == 0.0 && exp < 0) {
        throw std::invalid_argument("Нельзя возводить 0 в отрицательную степень (деление на ноль).");
    }
    if (std::abs(exp) > 1000) {
        throw std::invalid_argument("Слишком большая степень для простой рекурсии (риск переполнения стека).");
    }
    if (exp == 0) {
        return 1.0; // По соглашению C++ (как и std::pow), 0^0 == 1.0
    }
    if (exp < 0) {
        return 1.0 / powerRecursive(base, -exp);
    }
    return base * powerRecursive(base, exp - 1);
}

double powerIterative(double base, int exp) {
    if (base == 0.0 && exp < 0) {
        throw std::invalid_argument("Нельзя возводить 0 в отрицательную степень (деление на ноль).");
    }
    if (exp == 0) {
        return 1.0;
    }
    bool isNegative = (exp < 0);
    long long absExp = std::abs(static_cast<long long>(exp)); // Защита от INT_MIN
    double result = 1.0;
    for (long long i = 0; i < absExp; ++i) {
        result *= base;
    }
    return isNegative ? (1.0 / result) : result;
}

void comparePowerPerformance(double base, int exp, int iterations) {
    if (iterations <= 0) {
        throw std::invalid_argument("Количество итераций должно быть положительным.");
    }
    // Проверяем корректность аргументов один раз до старта замеров
    volatile double res = powerRecursive(base, exp);

    auto startRec = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < iterations; ++i) {
        res = powerRecursive(base, exp);
    }
    auto endRec = std::chrono::high_resolution_clock::now();

    auto startIter = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < iterations; ++i) {
        res = powerIterative(base, exp);
    }
    auto endIter = std::chrono::high_resolution_clock::now();

    auto startStd = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < iterations; ++i) {
        res = std::pow(base, exp);
    }
    auto endStd = std::chrono::high_resolution_clock::now();

    auto timeRec = std::chrono::duration_cast<std::chrono::microseconds>(endRec - startRec).count();
    auto timeIter = std::chrono::duration_cast<std::chrono::microseconds>(endIter - startIter).count();
    auto timeStd = std::chrono::duration_cast<std::chrono::microseconds>(endStd - startStd).count();

    std::cout << "\nРезультаты замера (" << iterations << " вызовов для " << base << "^" << exp << "):\n";
    std::cout << "  Рекурсивная функция : " << timeRec << " мкс\n";
    std::cout << "  Итеративная функция : " << timeIter << " мкс\n";
    std::cout << "  Встроенная std::pow : " << timeStd << " мкс\n";
}
