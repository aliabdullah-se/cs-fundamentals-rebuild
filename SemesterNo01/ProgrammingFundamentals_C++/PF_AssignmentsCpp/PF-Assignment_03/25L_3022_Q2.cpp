#include <iostream>
using namespace std;

int findKthLargest(int arr[], int n, int k)

{ // simple sorting (descending order)
    // to easily figure out kth order element

    // Each occurrence occupies a rank. For [9, 9, 4] the second largest
    // is still 9 because sorting keeps both copies.
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            if (arr[i] < arr[j])
            {
                int temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }

    // The caller passes k as a one-based rank in the now-sorted array.
    return arr[k - 1]; // k-th largest
}

int main()
{
    int n, k;
    cout << "Enter number of elements (1-100): ";
    if (!(cin >> n) || n < 1 || n > 100)
    {
        cerr << "Enter a size from 1 to 100.\n";
        return 1;
    }

    int arr[100]; // setting elements limits

    cout << "Enter " << n << " integers: " << endl;
    for (int i = 0; i < n; i++)
    {
        cout << "Enter the " << i + 1 << " Value: " << endl;

        if (!(cin >> arr[i]))
        {
            cerr << "Expected an integer array element.\n";
            return 1;
        }
    }

    cout << "Enter k: ";
    // The caller uses ranks 1 through n. Reject zero here because subtracting one would
    // produce a negative index.
    if (!(cin >> k) || k < 1 || k > n)
    {
        cerr << "Rank must be between 1 and the array size.\n";
        return 1;
    }

    cout << "The " << k << "-th largest number is: " << findKthLargest(arr, n, k);

    return 0;
}
