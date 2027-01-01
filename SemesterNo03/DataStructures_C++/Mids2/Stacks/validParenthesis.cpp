#include <iostream>
#include <stack>
#include <string>

bool hasBalancedBrackets(const std::string &text)
{
    // Each opening bracket pushes the character that must close it.
    std::stack<char> expected;
    for (char character : text)
    {
        switch (character)
        {
            case '(':
                expected.push(')');
                break;
            case '[':
                expected.push(']');
                break;
            case '{':
                expected.push('}');
                break;
            case ')':
            case ']':
            case '}':
                if (expected.empty() || expected.top() != character)
                    return false;
                expected.pop();
                break;
        }
    }
    // A prefix such as "([]" has no mismatched closing bracket, but the stack still holds the
    // missing ')'.
    return expected.empty();
}

int main()
{
    std::string text;
    if (!std::getline(std::cin, text))
        return 0;
    std::cout << (hasBalancedBrackets(text) ? "Balanced\n" : "Unbalanced\n");
}
