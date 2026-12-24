"""Задание 4 (Вариант 2): Группировка анаграмм с использованием словаря."""


def group_anagrams(words: list[str]) -> list[list[str]]:
    """Группирует слова-анаграммы в отдельные списки."""
    groups: dict[str, list[str]] = {}
    for word in words:
        # Ключ — отсортированные буквы слова в нижнем регистре
        key = "".join(sorted(word.lower()))
        if key not in groups:
            groups[key] = []
        groups[key].append(word)
    return list(groups.values())


def main() -> None:
    words = ["eat", "tea", "tan", "ate", "nat", "bat"]
    result = group_anagrams(words)

    print("Исходный список:", words)
    print("Группы анаграмм:")
    for group in result:
        print(" ", group)


if __name__ == "__main__":
    main()
