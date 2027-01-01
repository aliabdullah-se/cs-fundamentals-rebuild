#include <iostream>
using namespace std;

int main()
{
    int a, b, c;
    cout << "Enter Values in 3 Integers: " << endl;
    if (!(cin >> a >> b >> c))
    {
        cerr << "Enter three integers.\n";
        return 1;
    }

    const int *ptr_1 = &a;
    int *const ptr_2 = &b;
    // With const on both sides of the star, the address is fixed and c is read-only through ptr_3.
    const int *const ptr_3 = &c;

    cout << "All and Addresses are :" << endl;
    cout << "address of a: " << ptr_1 << endl;
    cout << "address of b: " << ptr_2 << endl;
    cout << "address of c: " << ptr_3 << endl;

    cout << "All the Values are: " << endl;
    cout << "Value of a: " << *ptr_1 << endl;
    cout << "Value of b: " << *ptr_2 << endl;
    cout << "Value of c: " << *ptr_3 << endl;

    // A pointer to const can be rebound. A const pointer can modify its mutable pointee.
    // After this assignment ptr_1 and ptr_3 both read c. The original
    // value of a stays where it was because only an address was copied.
    ptr_1 = &c;
    *ptr_2 = 20;
    cout << "After rebinding ptr_1, it reads " << *ptr_1 << '\n';
    cout << "After writing through ptr_2, b is " << b << '\n';
    return 0;
}