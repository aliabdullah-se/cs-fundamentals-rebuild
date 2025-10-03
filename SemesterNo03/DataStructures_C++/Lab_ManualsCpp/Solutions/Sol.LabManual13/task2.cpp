// Lab 13, Task 2: Maze Escape (BFS on a Grid)

#include <iostream>
#include <queue>
using namespace std;

const int ROWS = 5, COLS = 8;

// Up, down, left, right
int dr[] = {-1, 1, 0, 0};
int dc[] = {0, 0, -1, 1};

// Finds the fewest moves from (sr,sc) to (er,ec), or -1 if there is no way
// Time: O(R x C) because every cell enters the queue at most once and each
// cell checks only 4 neighbours. Space: O(R x C) for the arrays and queue
bool isCell(int row, int col) {
    return row >= 0 && row < ROWS && col >= 0 && col < COLS;
}

int shortestEscape(const char maze[ROWS][COLS + 1],
                   int sr, int sc, int er, int ec,
                   int dist[ROWS][COLS],
                   int parentR[ROWS][COLS], int parentC[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            dist[i][j] = -1;
            parentR[i][j] = -1;
            parentC[i][j] = -1;
        }
    }

    if (!isCell(sr, sc) || !isCell(er, ec) ||
        maze[sr][sc] == '#' || maze[er][ec] == '#')
        return -1;

    queue<pair<int, int> > q;
    dist[sr][sc] = 0;
    q.push(make_pair(sr, sc));

    while (!q.empty()) {
        pair<int, int> cur = q.front();
        q.pop();
        int r = cur.first;
        int c = cur.second;

        // When two shortest routes meet, the first discovery sets the parent. Changing
        // direction order can change the drawn route without changing its length.
        for (int d = 0; d < 4; d++) {
            int nr = r + dr[d];
            int nc = c + dc[d];

            if (!isCell(nr, nc)) continue;                                // outside the grid
            if (maze[nr][nc] == '#') continue;                           // wall
            if (dist[nr][nc] != -1) continue;                            // already reached

            // Every move costs one step. FIFO order makes the first distance final,
            // so marking the cell now also prevents duplicate queue entries.
            dist[nr][nc] = dist[r][c] + 1;
            // Store the predecessor coordinates for tracing the route from the exit back to the start.
            parentR[nr][nc] = r;
            parentC[nr][nc] = c;
            q.push(make_pair(nr, nc));
        }
    }
    return dist[er][ec];
}

// Goes back from E to S through the parents and writes * on the way, then prints
// Time: O(R x C) for the walk back (at most R x C cells) and the printing
void markRoute(char maze[ROWS][COLS + 1],
               int sr, int sc, int er, int ec,
               const int parentR[ROWS][COLS], const int parentC[ROWS][COLS]) {
    if (!isCell(sr, sc) || !isCell(er, ec))
        return;

    // A zero-length route has no intermediate cells to mark.
    if (sr != er || sc != ec) {
        int r = parentR[er][ec];
        int c = parentC[er][ec];
        while (r != sr || c != sc) {
            if (!isCell(r, c))
                return;
            maze[r][c] = '*';
            // Read both coordinates from the same cell. Updating r first would make the column
            // lookup use a different row.
            int pr = parentR[r][c];
            int pc = parentC[r][c];
            r = pr;
            c = pc;
        }
    }
    for (int i = 0; i < ROWS; i++) {
        cout << maze[i] << endl;
    }
}

// Small helper so every test starts with a fresh copy of the maze
void loadMaze(char maze[ROWS][COLS + 1]) {
    const char* original[ROWS] = {
        "S.#.....",
        ".##.###.",
        "....#...",
        "#.#...#E",
        "..#.#..."
    };
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j <= COLS; j++) {
            maze[i][j] = original[i][j];
        }
    }
}

// Runs one test: prints the moves and then the route (or "No way out")
void runTest(char maze[ROWS][COLS + 1]) {
    int dist[ROWS][COLS], parentR[ROWS][COLS], parentC[ROWS][COLS];
    int moves = shortestEscape(maze, 0, 0, 3, 7, dist, parentR, parentC);
    cout << moves << endl;
    if (moves == -1) {
        cout << "No way out" << endl;
    } else {
        markRoute(maze, 0, 0, 3, 7, parentR, parentC);
    }
}

int main() {
    char maze[ROWS][COLS + 1];

    // Test 1: the original maze
    cout << "Test 1: original maze" << endl;
    loadMaze(maze);
    runTest(maze);

    // Test 2: wall at (2,4) removed
    cout << endl << "Test 2: maze[2][4] = '.'" << endl;
    loadMaze(maze);
    maze[2][4] = '.';
    runTest(maze);

    // Test 3: wall placed at (2,1), which blocks the only way down from the top
    cout << endl << "Test 3: maze[2][1] = '#'" << endl;
    loadMaze(maze);
    maze[2][1] = '#';
    runTest(maze);

    return 0;
}

