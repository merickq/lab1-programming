class Stack:
    """Реализация структуры данных 'Стек' (LIFO) на базе встроенного списка."""

    def __init__(self):
        self._data = []

    def push(self, value) -> None:
        """Добавляет элемент на вершину стека."""
        self._data.append(value)
        print(f"[push] Добавлен элемент: {value}")

    def is_empty(self) -> bool:
        """Возвращает True, если стек пуст."""
        return len(self._data) == 0

    def size(self) -> int:
        """Возвращает количество элементов в стеке."""
        return len(self._data)

    def pop(self):
        """Извлекает и возвращает верхний элемент стека."""
        if self.is_empty():
            raise IndexError(
                "Ошибка (pop): невозможно извлечь элемент из пустого стека!"
            )
        value = self._data.pop()
        print(f"[pop]  Извлечён элемент: {value}")
        return value

    def peek(self):
        """Возвращает верхний элемент стека без его удаления."""
        if self.is_empty():
            raise IndexError("Ошибка (peek): стек пуст!")
        return self._data[-1]

    def __str__(self) -> str:
        return f"Состояние стека (дно -> вершина): {self._data} (размер: {self.size()})"


def main():
    stack = Stack()

    print("1. Проверка пустого стека:")
    print(stack)
    print(f"Стек пуст? {'Да' if stack.is_empty() else 'Нет'}\n")

    print("2. Краевой случай — попытка pop() и peek() на пустом стеке:")
    try:
        stack.pop()
    except IndexError as e:
        print(e)
    try:
        stack.peek()
    except IndexError as e:
        print(e)

    print("\n3. Добавление элементов (push):")
    stack.push(10)
    stack.push(20)
    stack.push(30)
    print(stack)
    print(f"Верхний элемент (peek): {stack.peek()}\n")

    print("4. Извлечение элементов (pop):")
    stack.pop()
    print(stack)
    stack.pop()
    stack.pop()
    print(stack)

    print("\n5. Повторная попытка pop() после полного опустошения:")
    try:
        stack.pop()
    except IndexError as e:
        print(e)


if __name__ == "__main__":
    main()
