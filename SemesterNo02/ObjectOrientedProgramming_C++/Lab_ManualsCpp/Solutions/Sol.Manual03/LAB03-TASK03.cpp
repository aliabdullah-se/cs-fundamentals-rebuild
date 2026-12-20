#include <iostream>
#include <vector>
using namespace std;

using Grid = vector<vector<int>>;

void printDiagonal(const Grid &grid, int row, int col)
{
    const int cols = static_cast<int>(grid.front().size());
    // Moving up and right keeps the walk on one diagonal.
    while (row >= 0 && col < cols)
    {
        cout << ' ' << grid[row][col];
        --row;
        ++col;
    }
}

void traverse(const Grid &grid)
{
    const int rows = static_cast<int>(grid.size());
    const int cols = static_cast<int>(grid.front().size());
    cout << "Traversal diagonally:";

    // Start along the left edge, then the bottom edge from column one to skip the shared corner.
    for (int row = 0; row < rows; ++row)
        printDiagonal(grid, row, 0);
    for (int col = 1; col < cols; ++col)
        printDiagonal(grid, rows - 1, col);
    cout << '\n';
}

int main()
{
    int rows, cols;
    cout << "Enter positive row and column counts: ";
    if (!(cin >> rows >> cols) || rows <= 0 || cols <= 0)
    {
        cerr << "Grid dimensions must be positive integers.\n";
        return 1;
    }

    Grid grid(rows, vector<int>(cols));
    cout << "Enter the grid values: ";
    for (auto &row : grid)
    {
        for (int &value : row)
        {
            if (!(cin >> value))
            {
                cerr << "Expected an integer for each grid cell.\n";
                return 1;
            }
        }
    }

    cout << "Entered grid:\n";
    for (const auto &row : grid)
    {
        cout << '{';
        for (size_t col = 0; col < row.size(); ++col)
        {
            if (col > 0)
                cout << ", ";
            cout << row[col];
        }
        cout << "}\n";
    }

    traverse(grid);
}
