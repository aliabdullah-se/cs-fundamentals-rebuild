#include <iostream>
using namespace std;

// Reset the caller's integer and return the input address for inspecting the same object.
int *resetToZero(int *value)
{
    if (value != nullptr)
        *value = 0;
    return value;
}

int main()
{
    int number;
    cout << "Enter an integer to reset: ";
    if (!(cin >> number))
    {
        cerr << "Expected an integer.\n";
        return 1;
    }

    const int *reset = resetToZero(&number);
    cout << "The reset value is: " << *reset << '\n';
}
