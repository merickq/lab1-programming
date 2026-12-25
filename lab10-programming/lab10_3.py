"""Задание 3 (Вариант 2): Журнал успеваемости (ФИО, оценка) — средний балл и отличники."""

import csv


def analyze_grades(filename: str) -> None:
    """Читает файл с оценками студентов, вычисляет средний балл и выводит отличников."""
    grades: list[tuple[str, int]] = []

    try:
        with open(filename, "r", encoding="utf-8", newline="") as file:
            reader = csv.DictReader(file)

            # Проверка наличия обязательных столбцов
            if not reader.fieldnames or "ФИО" not in reader.fieldnames or "Оценка" not in reader.fieldnames:
                print("Ошибка: неверный формат заголовка CSV (ожидаются столбцы 'ФИО' и 'Оценка').")
                return

            for row_num, row in enumerate(reader, start=2):
                name = (row.get("ФИО") or "").strip()
                raw_grade = (row.get("Оценка") or "").strip()

                if not name or not raw_grade:
                    print(f"Предупреждение (строка {row_num}): пропущена неполная запись.")
                    continue

                try:
                    grade = int(raw_grade)
                    if grade < 1 or grade > 5:
                        print(f"Предупреждение (строка {row_num}): некорректная оценка {grade} для '{name}'.")
                        continue
                    grades.append((name, grade))
                except ValueError:
                    print(f"Предупреждение (строка {row_num}): оценка '{raw_grade}' не является целым числом.")
    except FileNotFoundError:
        print(f"Ошибка: файл '{filename}' не найден!")
        return
    except PermissionError:
        print(f"Ошибка: нет прав на чтение файла '{filename}'!")
        return

    if not grades:
        print("Нет корректных записей об оценках для анализа.")
        return

    avg_score = sum(g for _, g in grades) / len(grades)
    excellent_students = [name for name, g in grades if g == 5]

    print("\n=== Журнал успеваемости ===")
    print(f"Всего студентов (корректных записей): {len(grades)}")
    print(f"Средний балл группы: {avg_score:.2f}")
    print("Отличники (оценка 5):")
    if excellent_students:
        for student in excellent_students:
            print(f"  - {student}")
    else:
        print("  Отличников нет.")


def main() -> None:
    analyze_grades("grades.csv")


if __name__ == "__main__":
    main()
