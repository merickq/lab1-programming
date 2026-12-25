"""Задание 1: Чтение текстового файла и фильтрация строк со словом ERROR."""


def filter_errors(filename: str) -> None:
    """Читает файл построчно и выводит строки, содержащие слово ERROR."""
    try:
        with open(filename, "r", encoding="utf-8") as file:
            found = 0
            total_lines = 0

            for line_num, line in enumerate(file, start=1):
                total_lines += 1
                if "ERROR" in line:
                    print(f"Строка {line_num}: {line.strip()}")
                    found += 1

            # Обработка краевых случаев: пустой файл или нет совпадений
            if total_lines == 0:
                print(f"Файл '{filename}' пуст.")
            elif found == 0:
                print(f"В файле '{filename}' строки со словом 'ERROR' не найдены.")
            else:
                print(f"\nНайдено строк с ERROR: {found}")
    except FileNotFoundError:
        print(f"Ошибка: файл '{filename}' не найден!")
    except PermissionError:
        print(f"Ошибка: нет прав на чтение файла '{filename}'!")
    except UnicodeDecodeError:
        print(f"Ошибка: неверная кодировка файла '{filename}' (ожидается UTF-8)!")


def main() -> None:
    filter_errors("app.log")


if __name__ == "__main__":
    main()
