#include <iostream>
#include <memory>
#include <utility>
#include <vector>
using namespace std;

// One unique pointer owns each row. Every row has the same length as the row count.
using Grid = vector<unique_ptr<int[]>>;

void display(const Grid &grid)
{
    for (const auto &row : grid)
    {
        cout << '{';
        for (size_t col = 0; col < grid.size(); ++col)
        {
            if (col > 0)
                cout << ", ";
            cout << row[col];
        }
        cout << "}\n";
    }
}

void transposeArray(Grid &grid)
{
    // For a three-by-three grid, (0, 2) exchanges with (2, 0). Starting
    // each inner loop beyond the diagonal prevents the reverse exchange.
    for (size_t row = 0; row < grid.size(); ++row)
    {
        // Each pair across the main diagonal is swapped exactly once.
        for (size_t col = row + 1; col < grid.size(); ++col)
            swap(grid[row][col], grid[col][row]);
    }
}

int main()
{
    int size;
    cout << "Enter the size of the square grid: ";
    if (!(cin >> size) || size <= 0)
    {
        cerr << "Grid size must be positive.\n";
        return 1;
    }

    Grid grid;
    grid.reserve(size);
    for (int row = 0; row < size; ++row)
    {
        auto values = make_unique<int[]>(size);
        cout << "Enter " << size << " integers for row " << row + 1 << ": ";
        for (int col = 0; col < size; ++col)
        {
            if (!(cin >> values[col]))
            {
                cerr << "Expected an integer matrix element.\n";
                return 1;
            }
        }
        // Hand ownership of the completed row to the grid.
        grid.push_back(move(values));
    }

    cout << "Original grid\n";
    display(grid);
    transposeArray(grid);
    cout << "Transposed grid\n";
    display(grid);
}
