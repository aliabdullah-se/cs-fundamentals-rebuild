#include <iostream>
using namespace std;

// Each row has 2 * level - 1 stars and height - level leading spaces.
void printRow(int height, int level)
{
    for (int space = level; space < height; ++space)
        cout << ' ';
    // Multiplying by 2LL widens the expression before doubling the level, even when level
    // itself is an int.
    for (long long star = 0; star < 2LL * level - 1; ++star)
        cout << '*';
    cout << '\n';
}

int main()
{
    int height;
    cout << "Enter number of levels to the center of the diamond: ";
    if (!(cin >> height) || height <= 0)
    {
        cerr << "Diamond height must be positive.\n";
        return 1;
    }
    // Both loops exclude the widest level. Printing it separately yields
    // one center row even for a diamond of height one.
    for (int level = 1; level < height; ++level)
        printRow(height, level);
    printRow(height, height);
    for (int level = height - 1; level >= 1; --level)
        printRow(height, level);
}
