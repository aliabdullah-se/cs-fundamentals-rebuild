#include <iostream>
#include <limits>
using namespace std;

int main()
{
    int rows, cols;
    cout << "Enter number of rows and columns: ";
    if (!(cin >> rows >> cols) || rows <= 0 || cols <= 0)
    {
        cerr << "Both dimensions must be positive integers.\n";
        return 1;
    }

    long long totalTraps = 0;
    long long previousRowOnes = 0;
    cout << "Enter grid values (0 or 1):\n";
    for (int row = 0; row < rows; ++row)
    {
        int currentRowOnes = 0;
        for (int col = 0; col < cols; ++col)
        {
            int value;
            if (!(cin >> value) || (value != 0 && value != 1))
            {
                cerr << "Each grid value must be 0 or 1.\n";
                return 1;
            }
            currentRowOnes += value;
        }

        // An empty row leaves the preceding non-empty row available for pairing.
        if (currentRowOnes > 0)
        {
            const long long pairs = previousRowOnes * currentRowOnes;
            if (pairs > numeric_limits<long long>::max() - totalTraps)
            {
                cerr << "The trap count is too large.\n";
                return 1;
            }
            totalTraps += pairs;
            previousRowOnes = currentRowOnes;
        }
    }

    cout << "Total Traps = " << totalTraps << '\n';
}
