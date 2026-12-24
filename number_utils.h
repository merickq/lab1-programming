#ifndef NUMBER_UTILS_H
#define NUMBER_UTILS_H

#include <vector>

// Проверка числа на простоту
bool isPrime(long long n);

// Проверка числа на совершенство
bool isPerfect(long long n);

// Разложение числа на простые множители
std::vector<long long> primeFactors(long long n);

#endif
