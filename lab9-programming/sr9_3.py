"""Самостоятельная работа (Задание 3): Ленивый генератор разбиения на батчи."""

from typing import Iterable, Iterator, TypeVar

T = TypeVar("T")


def batch_generator(iterable: Iterable[T], size: int) -> Iterator[list[T]]:
    """Лениво разбивает последовательность на подсписки (батчи) заданного размера."""
    if size <= 0:
        raise ValueError("Размер батча должен быть больше нуля.")

    batch: list[T] = []
    for item in iterable:
        batch.append(item)
        if len(batch) == size:
            yield batch
            batch = []

    # Возвращаем остаток, если он не пустой
    if batch:
        yield batch


def main() -> None:
    numbers = list(range(1, 12))  # [1, 2, ..., 11]
    print("Исходный список:", numbers)
    print("Разбиение на батчи по 3 элемента:")
    for chunk in batch_generator(numbers, 3):
        print(" ", chunk)


if __name__ == "__main__":
    main()
