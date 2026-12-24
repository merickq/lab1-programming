"""Модуль для работы с числами с обработкой краевых случаев."""


def _validate_int(n: int) -> None:
    """Проверяет, что передано именно целое число (не bool и не float)."""
    if isinstance(n, bool) or not isinstance(n, int):
        raise TypeError(f"Ожидалось целое число (int), получено: {type(n).__name__}")


def is_prime(n: int) -> bool:
    """Проверяет, является ли число простым."""
    _validate_int(n)
    if n < 2:
        return False
    if n == 2:
        return True
    if n % 2 == 0:
        return False
    i = 3
    while i * i <= n:
        if n % i == 0:
            return False
        i += 2
    return True


def is_perfect(n: int) -> bool:
    """Проверяет, является ли число совершенным."""
    _validate_int(n)
    if n < 2:
        return False
    divisors_sum = 1
    i = 2
    while i * i <= n:
        if n % i == 0:
            divisors_sum += i
            if i != n // i:
                divisors_sum += n // i
        i += 1
    return divisors_sum == n


def prime_factors(n: int) -> list[int]:
    """Возвращает список простых множителей числа n."""
    _validate_int(n)
    if n < 2:
        return []  # Для отрицательных, 0 и 1 разложения на простые множители нет
    factors = []
    while n % 2 == 0:
        factors.append(2)
        n //= 2
    divisor = 3
    while divisor * divisor <= n:
        while n % divisor == 0:
            factors.append(divisor)
            n //= divisor
        divisor += 2
    if n > 1:
        factors.append(n)
    return factors
