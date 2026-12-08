#include <iostream>
using namespace std;

const int ROWS = 6, COLS = 8;

/*
  Think about it: on a 1000 x 1000 grid that is all land, one island has 1,000,000
  cells, so fillIsland would go about a million calls deep. Every call takes some
  space on the call stack and the stack is small (usually only a few MB), so the
  program would crash with a stack overflow. The fix is to use our own stack (like
  an array or a linked list stack allocated on the heap) that stores the cells still
  to visit. Push the starting cell, then keep popping a cell, marking it visited,
  counting it and pushing its unvisited land neighbours until the stack is empty.
  The heap has far more room than the call stack so it does not crash.
*/

// O(cells in the island), each cell is visited once
int fillIsland(const char grid[ROWS][COLS + 1], bool visited[ROWS][COLS], int r, int c) {
    if (r < 0 || r >= ROWS || c < 0 || c >= COLS)
        return 0;
    if (grid[r][c] != '#' || visited[r][c])
        return 0;

    visited[r][c] = true;
    return 1 + fillIsland(grid, visited, r - 1, c)
             + fillIsland(grid, visited, r + 1, c)
             + fillIsland(grid, visited, r, c - 1)
             + fillIsland(grid, visited, r, c + 1);
}

// O(rows * cols), every cell is checked once and filled at most once
int countIslands(const char grid[ROWS][COLS + 1], int& largest) {
    bool visited[ROWS][COLS];
    for (int i = 0; i < ROWS; i++)
        for (int j = 0; j < COLS; j++)
            visited[i][j] = false;

    int islands = 0;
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
