#include <array>
#include <cstddef>
#include <iostream>
#include <optional>

template <std::size_t capacity>
class ArrayStack
{
    std::array<int, capacity> elements{};
    std::size_t count = 0;

public:
    // Count identifies both the next free slot and the number of values currently on the stack.
    bool push(int value)
    {
        if (count == capacity)
            return false;
        elements[count++] = value;
        return true;
    }

    std::optional<int> peek() const
    {
        // Every int, including zero and negative values, is a valid element. An empty optional
        // keeps absence distinct from the stored values.
        if (count == 0)
            return std::nullopt;
        return elements[count - 1];
    }

    std::optional<int> pop()
    {
        if (count == 0)
            return std::nullopt;
        return elements[--count];
    }
};

int main()
{
    ArrayStack<3> stack;
    stack.push(10);
    stack.push(20);
    stack.push(30);
    if (!stack.push(40))
        std::cout << "Stack is full.\n";

    while (const auto value = stack.pop())
        std::cout << *value << '\n';
    if (!stack.peek())
        std::cout << "Stack is empty.\n";
    return 0;
}
