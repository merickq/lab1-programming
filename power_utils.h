#ifndef POWER_UTILS_H
#define POWER_UTILS_H

// Рекурсивное возведение числа в целую степень
double powerRecursive(double base, int exp);

// Итеративное возведение числа в целую степень
double powerIterative(double base, int exp);

// Сравнение производительности рекурсии, итерации и std::pow
void comparePowerPerformance(double base, int exp, int iterations = 1000000);

#endif
