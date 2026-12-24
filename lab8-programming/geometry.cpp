#include "geometry.h"
#include <stdexcept>

double circleArea(double radius, double pi) {
    if (radius <= 0) {
        throw std::invalid_argument("Радиус должен быть больше нуля.");
    }
    if (pi <= 0) {
        throw std::invalid_argument("Значение числа пи должно быть больше нуля.");
    }
    return pi * radius * radius;
}

double rectangleArea(double width, double height) {
    if (width <= 0 || height <= 0) {
        throw std::invalid_argument("Ширина и высота должны быть больше нуля.");
    }
    return width * height;
}

double triangleArea(double base, double height) {
    if (base <= 0 || height <= 0) {
        throw std::invalid_argument("Основание и высота должны быть больше нуля.");
    }
    return 0.5 * base * height;
}
