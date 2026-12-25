"""Задание 2: Чтение чисел из файла и вычисление статистики (сумма, среднее, максимум)."""


def analyze_numbers(filename: str) -> dict | None:
    """Читает числа из файла (по одному на строку) и возвращает статистику."""
    numbers: list[float] = []

    try:
        with open(filename, "r", encoding="utf-8") as file:
            for line_num, raw_line in enumerate(file, start=1):
                line = raw_line.strip()
                if not line:
                    continue  # Пропускаем пустые строки
                try:
                    num = float(line)
                    numbers.append(num)
                except ValueError:
                    print(f"Предупреждение (строка {line_num}): пропущено некорректное значение '{line}'")
    except FileNotFoundError:
        print(f"Ошибка: файл '{filename}' не найден!")
        return None
    except PermissionError:
        print(f"Ошибка: нет прав на чтение файла '{filename}'!")
        return None

    # Краевой случай: в файле нет ни одного корректного числа
    if not numbers:
        print(f"Ошибка: в файле '{filename}' нет корректных чисел для расчёта.")
        return None

    total = sum(numbers)
    return {
        "count": len(numbers),
        "sum": total,
        "average": total / len(numbers),
        "max": max(numbers),
        "min": min(numbers),
    }


def main() -> None:
    stats = analyze_numbers("numbers.txt")
    if stats is not None:
        print(f"\nОбработано чисел: {stats['count']}")
        print(f"Сумма: {stats['sum']:.2f}")
        print(f"Среднее: {stats['average']:.2f}")
        print(f"Максимум: {stats['max']:.2f}")
        print(f"Минимум: {stats['min']:.2f}")


if __name__ == "__main__":
    main()
