#include <algorithm>
#include <iostream>
using namespace std;

void mergeArrays(const int a[], int n1, const int b[], int n2, int result[])
{
    int i = 0, j = 0, k = 0;
    while (i < n1 && j < n2)
    {
        // Taking from a on equality preserves the original order of equal
        // values when a and b are consecutive runs of the same input.
        if (a[i] <= b[j])
            result[k++] = a[i++];
        else
            result[k++] = b[j++];
    }
    // After one input ends, the remaining sorted suffix can be copied in order.
    while (i < n1)
        result[k++] = a[i++];
    while (j < n2)
        result[k++] = b[j++];
}

bool readSortedArray(int values[], int capacity, int &size, const char *label)
{
    cout << "Enter size of " << label << " array: ";
    if (!(cin >> size) || size < 0 || size > capacity)
        return false;

    cout << "Enter " << size << " sorted numbers: ";
    for (int index = 0; index < size; ++index)
    {
        if (!(cin >> values[index]))
            return false;
    }
    // Equal neighbors are valid. A decrease breaks the assumption that each unread suffix
    // begins with its smallest value.
    return is_sorted(values, values + size);
}

int main()
{
    constexpr int capacity = 100;
    int a[capacity], b[capacity], combined[2 * capacity];
    int n1, n2;

    if (!readSortedArray(a, capacity, n1, "first") ||
        !readSortedArray(b, capacity, n2, "second"))
    {
        cerr << "Each array must contain 0 to 100 integers in ascending order.\n";
        return 1;
    }

    mergeArrays(a, n1, b, n2, combined);
    cout << "Merged sorted array:";
    for (int index = 0; index < n1 + n2; ++index)
        cout << ' ' << combined[index];
    cout << '\n';
}
