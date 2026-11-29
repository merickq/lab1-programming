import re


def split_sentences(text: str) -> list[str]:
    # Убираем пробелы по краям
    text = text.strip()
    if not text:
        return []

    # Разделяем текст по пробелам, которые идут сразу после . ! или ?
    parts = re.split(r"(?<=[.!?])\s+", text)
    return [p.strip() for p in parts if p.strip()]


def test_split(text: str, test_name: str) -> None:
    print(f"=== {test_name} ===")
    print(f'Исходный текст: "{text}"')

    result = split_sentences(text)
    if not result:
        print("Предложений не найдено (текст пустой).\n")
        return

    print("Результат:")
    for i, sentence in enumerate(result, 1):
        print(f"{i}) {sentence}")
    print()


def main():
    text = "Привет, мир!   Как дела? Всё хорошо...   А тут нет точки в конце"
    test_split(text, "Обычный текст")

    # Краевые случаи
    test_split("", "Пустая строка")
    test_split("     ", "Только пробелы")
    test_split("Просто одно предложение без знаков", "Без знаков препинания")


if __name__ == "__main__":
    main()
