#include <iostream>
#include <vector>
using namespace std;

using Grid = vector<vector<int>>;

Grid compressedGrid(const Grid &grid)
{
    // Create one result row per source row. An all-zero row becomes
    // empty, so the following rows keep their original indices.
    Grid compressed(grid.size());
    for (size_t row = 0; row < grid.size(); ++row)
    {
        for (int value : grid[row])
        {
            // Appending in scan order preserves the relative positions of retained values,
            // including negatives and duplicates.
            if (value != 0)
                compressed[row].push_back(value);
        }
    }
    return compressed;
}

void displayRow(const vector<int> &row)
{
    for (int value : row)
        cout << ' ' << value;
    cout << '\n';
}

int main()
{
    int rows, cols;
    cout << "Enter the number of rows and columns: ";
    if (!(cin >> rows >> cols) || rows <= 0 || cols <= 0)
    {
        cerr << "Grid dimensions must be positive integers.\n";
        return 1;
    }

    Grid warehouse(rows, vector<int>(cols));
    for (int row = 0; row < rows; ++row)
    {
        cout << "Enter " << cols << " values for row " << row << ": ";
        // The reference writes each input directly into its cell. A loop variable copied by
        // value would leave the row full of zeros.
        for (int &value : warehouse[row])
        {
            if (!(cin >> value))
            {
                cerr << "Expected an integer inventory value.\n";
                return 1;
            }
        }
    }

    cout << "\nOriginal Grid\n";
    for (const auto &row : warehouse)
        displayRow(row);

    // Compression returns a new grid, leaving the original rows available for comparison with
    // the compact result.
    const Grid compact = compressedGrid(warehouse);
    cout << "\nCompressed Inventory (Jagged Array)\n";
    for (size_t row = 0; row < compact.size(); ++row)
    {
        cout << "Shelf " << row << " (Size " << compact[row].size() << "):";
        displayRow(compact[row]);
    }
}
