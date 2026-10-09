#include <iostream>
using namespace std;

// The reference changes the caller's variable. The return value is a separate copy.
long long increment(long long &number)
{
    number += 10;
    return number;
}

int main()
{
    int input;
    cout << "Enter an integer: ";
    if (!(cin >> input))
    {
        cerr << "Expected an integer.\n";
        return 1;
    }

    // Start with a wider object so adding ten to an input at INT_MAX
    // can succeed inside the function before the result is returned.
    long long number = input;
    const long long returned = increment(number);
    cout << "After reference increment: " << number << '\n';

    // Change a value derived from the copy to make the two results easy to compare.
    const long long changedCopy = returned + 20;
    cout << "Changed returned copy: " << changedCopy << '\n';
    cout << "Original variable after changing the copy: " << number << '\n';
}
