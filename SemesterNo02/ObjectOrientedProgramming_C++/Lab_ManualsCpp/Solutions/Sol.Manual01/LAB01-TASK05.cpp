#include <iostream>
#include <limits>
using namespace std;

bool cubeByRef(int &value)
{
    // Widen before negating so the magnitude of the minimum int is representable.
    const long long magnitude = value < 0 ? -1LL * value : value;
    // A negative result has one more unit of range on a two's-complement
    // machine, so compare its magnitude against the magnitude of INT_MIN.
    const long long limit = value < 0 ? -1LL * numeric_limits<int>::min() : numeric_limits<int>::max();

    // Check the bound by division so the check itself cannot overflow.
    if (magnitude != 0 && magnitude > limit / magnitude / magnitude)
        return false;
    value = static_cast<int>(1LL * value * value * value);
    return true;
}

bool cubeByPtr(int *value)
{
    return value != nullptr && cubeByRef(*value);
}

int main()
{
    int first, second;
    cout << "Enter two integers to cube: ";
    if (!(cin >> first >> second))
    {
        cerr << "Expected two integers.\n";
        return 1;
    }

    if (!cubeByRef(first) || !cubeByPtr(&second))
    {
        cerr << "The cube is outside the integer range.\n";
        return 1;
    }

    cout << "Cube by reference: " << first << '\n';
    cout << "Cube by pointer: " << second << '\n';
}
