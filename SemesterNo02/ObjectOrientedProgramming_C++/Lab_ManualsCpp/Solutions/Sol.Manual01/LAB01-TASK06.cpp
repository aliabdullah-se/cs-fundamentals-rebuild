#include <iostream>
using namespace std;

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

    long long number = input;
    const long long returned = increment(number);
    cout << "After reference increment: " << number << '\n';
    const long long changedCopy = returned + 20;
    cout << "Changed returned copy: " << changedCopy << '\n';
    cout << "Original variable after changing the copy: " << number << '\n';
}
