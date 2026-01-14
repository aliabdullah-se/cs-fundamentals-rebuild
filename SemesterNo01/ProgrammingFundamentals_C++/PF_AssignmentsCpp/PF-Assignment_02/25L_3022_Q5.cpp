#include <cstdint>
#include <iostream>
#include <vector>
using namespace std;

int main()
{
    // Row 67 (starting from zero) is the last full row that fits in uint64_t.
    constexpr int maxRows = 68;
    int rows;
    cout << "Enter number of rows for Pascal's Triangle: ";
    if (!(cin >> rows) || rows < 1 || rows > maxRows)
    {
        cerr << "Enter a row count from 1 to " << maxRows << ".\n";
        return 1;
    }

    // Seed the first coefficient. The zero-filled suffix becomes available to later rows.
    vector<uint64_t> coefficients(rows, 0);
    coefficients[0] = 1;
    for (int row = 0; row < rows; ++row)
    {
        // Update right to left so both addends come from the previous row.
        for (int column = row; column > 0; --column)
            // The new rightmost slot starts at zero. Adding the previous row's last
            // coefficient gives the boundary value one.
            coefficients[column] += coefficients[column - 1];

        for (int space = 0; space < rows - row - 1; ++space)
            cout << ' ';
        for (int column = 0; column <= row; ++column)
        {
            if (column > 0)
                cout << ' ';
            cout << coefficients[column];
        }
        cout << '\n';
    }
}
