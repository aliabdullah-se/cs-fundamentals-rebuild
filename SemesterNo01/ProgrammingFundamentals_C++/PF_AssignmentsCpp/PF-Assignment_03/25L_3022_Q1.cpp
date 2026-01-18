#include <iostream>
using namespace std;

int removeDuplicates(int values[], int size)
{
    // The compact prefix contains the first occurrence of each value seen so far.
    int uniqueCount = 0;
    for (int index = 0; index < size; ++index)
    {
        int existing = 0;
        while (existing < uniqueCount && values[existing] != values[index])
            ++existing;
        // uniqueCount never exceeds index, so a new value can be copied
        // into the prefix without disturbing the unread suffix.
        if (existing == uniqueCount)
            values[uniqueCount++] = values[index];
    }
    // Only the returned prefix is meaningful. Slots past it can still contain values from the
    // original input.
    return uniqueCount;
}

void printArray(const int values[], int size)
{
    for (int index = 0; index < size; ++index)
    {
        if (index > 0)
            cout << ' ';
        cout << values[index];
    }
    cout << '\n';
}

int main()
{
    constexpr int capacity = 100;
    int values[capacity];
    int size;
    cout << "Enter number of elements (0-100): ";
    if (!(cin >> size) || size < 0 || size > capacity)
    {
        cerr << "Enter a size from 0 to 100.\n";
        return 1;
    }

    cout << "Enter " << size << " numbers:\n";
    for (int index = 0; index < size; ++index)
    {
        if (!(cin >> values[index]))
        {
            cerr << "Expected " << size << " integers.\n";
            return 1;
        }
    }

    cout << "Original Array\n";
    printArray(values, size);
    size = removeDuplicates(values, size);
    cout << "Array after removing duplicates:\n";
    printArray(values, size);
}
