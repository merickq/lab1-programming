"""Тестирование модуля number_utils (Вариант 2)."""

from number_utils import is_prime, is_perfect, prime_factors


def main() -> None:
    test_numbers = [-5, 0, 1, 2, 6, 17, 28, 84]
    print(f"{'Число':<8} | {'Простое':<10} | {'Совершенное':<12} | Множители")
    print("-" * 55)

    for num in test_numbers:
        prime_str = "Да" if is_prime(num) else "Нет"
        perfect_str = "Да" if is_perfect(num) else "Нет"
        factors = prime_factors(num)
        factors_str = " * ".join(map(str, factors)) if factors else "нет"
        print(f"{num:<8} | {prime_str:<10} | {perfect_str:<12} | {factors_str}")

    # Проверка обработки некорректного типа данных
    try:
        is_prime(3.5)  # type: ignore
    except TypeError as e:
        print(f"\nПроверка некорректного типа (3.5): {e}")


if __name__ == "__main__":
    main()
