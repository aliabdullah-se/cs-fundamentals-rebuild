#include <iostream>
#include <utility>
using namespace std;

int main()
{
    int a, b;
    cout << "Enter two integers: ";
    if (!(cin >> a >> b))
    {
        cerr << "Expected two integers.\n";
        return 1;
    }

    int *first = &a;
    int *second = &b;
    cout << "Before swapping: a = " << *first << ", b = " << *second << '\n';

    // Dereferencing passes the two original integers to swap.
    swap(*first, *second);
    cout << "After swapping: a = " << *first << ", b = " << *second << '\n';

    // Widen the first operand before multiplication so the product uses long long.
    cout << "Product: " << 1LL * (*first) * (*second) << '\n';
}
