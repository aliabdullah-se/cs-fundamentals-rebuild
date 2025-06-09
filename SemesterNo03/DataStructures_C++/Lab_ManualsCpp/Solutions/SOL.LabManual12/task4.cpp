#include <iostream>
#include <stack>
#include <utility>
using namespace std;

const int ROWS = 6, COLS = 8;

// An explicit stack keeps traversal depth independent of the C++ call stack.
int fillIsland(const char grid[ROWS][COLS + 1], bool visited[ROWS][COLS], int r, int c) {
    stack<pair<int, int>> pending;
    auto visit = [&](int row, int col) {
        // The extra column in each grid row holds the string terminator. It has no matching
        // entry in visited.
        if (row < 0 || row >= ROWS || col < 0 || col >= COLS)
            return;
        if (grid[row][col] != '#' || visited[row][col])
            return;
        // Mark on push so adjacent cells never queue the same position twice.
        visited[row][col] = true;
        pending.emplace(row, col);
    };

    visit(r, c);
    int size = 0;
    while (!pending.empty()) {
        const auto [row, col] = pending.top();
        pending.pop();
        ++size;
        // Only edge-sharing neighbors join this island. Corner contact forms a separate island.
        // Only shared edges connect land cells. Two isolated diagonal marks
        // therefore form two islands even though their corners touch.
        visit(row - 1, col);
        visit(row + 1, col);
        visit(row, col - 1);
        visit(row, col + 1);
    }
    return size;
}

// O(rows * cols), every cell is checked once and filled at most once
int countIslands(const char grid[ROWS][COLS + 1], int& largest) {
    bool visited[ROWS][COLS];
    for (int i = 0; i < ROWS; i++)
        for (int j = 0; j < COLS; j++)
            visited[i][j] = false;

    int islands = 0;
    // Reset the output on every call so an all-water grid cannot inherit a previous map's
    // largest island.
    largest = 0;

    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            if (grid[r][c] == '#' && !visited[r][c]) {
                islands++;
                int size = fillIsland(grid, visited, r, c);
                cout << "Island " << islands << " starts at (" << r << "," << c
                     << "), size " << size << endl;
                if (size > largest)
                    largest = size;
            }
        }
    }
    return islands;
}

int main() {
    char grid[ROWS][COLS + 1] = {
        "##..#...",
        "#...##..",
        "..#.....",
        ".###..##",
        "......#.",
        "#......."
    };

    int largest;
    int islands = countIslands(grid, largest);
    cout << islands << " islands, largest has " << largest << " cells" << endl;

    cout << endl << "After making (2,1) and (1,3) land:" << endl;
    grid[2][1] = '#';
    grid[1][3] = '#';

    islands = countIslands(grid, largest);
    cout << islands << " islands, largest has " << largest << " cells" << endl;

    return 0;
}
