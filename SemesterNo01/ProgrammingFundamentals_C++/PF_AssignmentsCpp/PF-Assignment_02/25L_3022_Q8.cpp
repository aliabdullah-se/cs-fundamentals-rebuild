#include <iostream>
using namespace std;

bool isPrime(long long number)
{
    if (number < 2)
        return false;
    if (number % 2 == 0)
        return number == 2;

    // A composite number has a factor at or below its square root.
    // For positive divisors this quotient check is equivalent to testing
    // divisor squared against number, without overflowing the square.
    for (long long divisor = 3; divisor <= number / divisor; divisor += 2)
    {
        if (number % divisor == 0)
            return false;
    }
    return true;
}

int main()
{
    int requested;
    cout << "Enter how many prime numbers you want: ";
    if (!(cin >> requested) || requested < 0)
    {
        cerr << "Enter a nonnegative prime count.\n";
        return 1;
    }

    int printed = 0;
    // Only a prime advances printed. The request limits how many values appear, not how high
    // the search may go.
    for (long long candidate = 2; printed < requested; ++candidate)
    {
        if (isPrime(candidate))
        {
            if (printed > 0)
                cout << ' ';
            cout << candidate;
            ++printed;
        }
    }
    cout << '\n';
}
