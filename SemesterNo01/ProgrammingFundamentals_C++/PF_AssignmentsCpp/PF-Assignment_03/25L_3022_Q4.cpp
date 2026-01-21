#include <algorithm>
#include <iostream>
using namespace std;

int longestOnesAfterRemoval(const int numbers[], int size)
{
    int left = 0;
    int zeros = 0;
    int longest = 0;
    // Both boundaries move only forward. Across all iterations the inner
    // loop can advance left at most size times.
    for (int right = 0; right < size; ++right)
    {
        if (numbers[right] == 0)
            ++zeros;
        // When a second zero arrives, advance only through the first one. The suffix between
        // the two can still extend the next run.
        while (zeros > 1)
        {
            if (numbers[left] == 0)
                --zeros;
            ++left;
        }
        // The window loses one element, including when all its elements are ones.
        longest = max(longest, right - left);
    }
    return longest;
}

int main()
{
    constexpr int capacity = 1000;
    int numbers[capacity];
    int size;
    cout << "Enter array size: ";
    if (!(cin >> size) || size < 1 || size > capacity)
    {
        cerr << "Enter a size from 1 to 1000.\n";
        return 1;
    }

    cout << "Enter " << size << " binary values: ";
    for (int index = 0; index < size; ++index)
    {
        if (!(cin >> numbers[index]) || (numbers[index] != 0 && numbers[index] != 1))
        {
            cerr << "Enter only 0 or 1.\n";
            return 1;
        }
    }

    cout << "Longest run of 1's after removing one element: "
         << longestOnesAfterRemoval(numbers, size) << '\n';
}
