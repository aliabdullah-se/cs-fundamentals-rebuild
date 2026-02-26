#include <iostream>

int digitSum(long long number)
{
    // The caller rejects negatives, so this branch covers exactly the single digits, including
    // zero.
    if (number < 10)
        return static_cast<int>(number);
    // Add the last digit now and recurse on the shorter prefix.
    return static_cast<int>(number % 10) + digitSum(number / 10);
}

int main()
{
    long long number;
    std::cout << "Enter a nonnegative integer: ";
    if (!(std::cin >> number) || number < 0)
    {
        std::cerr << "A nonnegative integer is required.\n";
        return 1;
    }

    std::cout << "Digit sum: " << digitSum(number) << '\n';
}
