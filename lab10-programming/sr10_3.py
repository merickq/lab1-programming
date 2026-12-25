"""Самостоятельная работа (Задание 3): Средний балл каждого студента из CSV (Python)."""

import csv


def calculate_student_averages(filename: str) -> None:
    """Читает CSV (ФИО, Предмет, Оценка) и выводит средний балл каждого студента."""
    student_grades: dict[str, list[int]] = {}

    try:
        with open(filename, "r", encoding="utf-8", newline="") as file:
            reader = csv.DictReader(file)
            required = {"ФИО", "Предмет", "Оценка"}
            if not reader.fieldnames or not required.issubset(set(reader.fieldnames)):
                print("Ошибка: в CSV должны быть столбцы 'ФИО', 'Предмет', 'Оценка'.")
                return

            for row_num, row in enumerate(reader, start=2):
                name = (row.get("ФИО") or "").strip()
                subject = (row.get("Предмет") or "").strip()
                raw_grade = (row.get("Оценка") or "").strip()

                if not name or not subject or not raw_grade:
                    print(f"Предупреждение (строка {row_num}): пропущена неполная строка.")
                    continue

                try:
                    grade = int(raw_grade)
                    if grade < 1 or grade > 5:
                        print(f"Предупреждение (строка {row_num}): оценка вне диапазона 1..5 ({grade}).")
                        continue
                    student_grades.setdefault(name, []).append(grade)
                except ValueError:
                    print(f"Предупреждение (строка {row_num}): некорректная оценка '{raw_grade}'.")
    except FileNotFoundError:
        print(f"Ошибка: файл '{filename}' не найден!")
        return

    if not student_grades:
        print("Нет корректных данных для расчёта.")
        return

    print("\n=== Средний балл студентов ===")
    for name, grades in sorted(student_grades.items()):
        avg = sum(grades) / len(grades)
        print(f"  {name}: {avg:.2f} (оценок: {len(grades)})")


def main() -> None:
    calculate_student_averages("student_grades.csv")


if __name__ == "__main__":
    main()
