#include "number_utils.h"

bool isPrime(long long n) {
    if (n < 2) {
        return false; // Отрицательные числа, 0 и 1 не простые
    }
    if (n == 2) {
        return true;
    }
    if (n % 2 == 0) {
        return false;
    }
    for (long long i = 3; i <= n / i; i += 2) {
        if (n % i == 0) {
            return false;
        }
    }
    return true;
}

bool isPerfect(long long n) {
    if (n < 2) {
        return false;
    }
    long long sum = 1;
    for (long long i = 2; i <= n / i; ++i) {
        if (n % i == 0) {
            sum += i;
            if (i != n / i) {
                sum += n / i;
            }
        }
    }
    return sum == n;
}

std::vector<long long> primeFactors(long long n) {
    std::vector<long long> factors;
    if (n < 2) {
        return factors; // Для n < 2 возвращаем пустой вектор
    }
    while (n % 2 == 0) {
        factors.push_back(2);
        n /= 2;
    }
    // Условие divisor <= n / divisor защищает от переполнения divisor * divisor
    for (long long divisor = 3; divisor <= n / divisor; divisor += 2) {
        while (n % divisor == 0) {
            factors.push_back(divisor);
            n /= divisor;
        }
    }
    if (n > 1) {
        factors.push_back(n);
    }
    return factors;
}
