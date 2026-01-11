#include <iostream>
using namespace std;

int main()
{
    int n;

    cout << "Enter number of lines: ";
    cin >> n;

    for (int i = n; i >= 1; i--)
    {
        // Dropping one level removes two stars. One extra leading space keeps the center
        // column fixed.
        for (int s = 1; s <= n - i; s++)
            cout << " ";

        for (int j = 1; j <= i; j++)
            cout << "*";

        // The first loop already printed the center star. Starting at two
        // adds i - 1 stars on the right for a total width of 2 * i - 1.
        for (int j = 2; j <= i; j++)
            cout << "*";

        cout << endl;
    }

    // The upper half already printed the one-star row, so the lower half starts at two.
    for (int i = 2; i <= n; i++)
    {
        for (int s = 1; s <= n - i; s++)
            cout << " ";

        for (int j = 1; j <= i; j++)
            cout << "*";

        for (int j = 2; j <= i; j++)
            cout << "*";

        cout << endl;
    }

    return 0;
}
