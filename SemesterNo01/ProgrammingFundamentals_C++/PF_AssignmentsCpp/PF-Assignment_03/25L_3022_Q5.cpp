#include <iostream>
using namespace std;

void arrangeJobs(int durations[], int customers[], int size)
{
    for (int index = 1; index < size; ++index)
    {
        // Save both fields before shifting. The duration and customer arrays
        // must undergo the same moves to keep each job attached to its owner.
        const int duration = durations[index];
        const int customer = customers[index];
        int position = index;
        // Shift longer jobs only, preserving arrival order among equal durations.
        while (position > 0 && durations[position - 1] > duration)
        {
            durations[position] = durations[position - 1];
            customers[position] = customers[position - 1];
            --position;
        }
        durations[position] = duration;
        customers[position] = customer;
    }
}

long long totalWaitTime(const int durations[], int size)
{
    long long elapsed = 0;
    long long total = 0;
    for (int index = 0; index < size; ++index)
    {
        // This customer waits for the earlier jobs. Its own duration affects later customers.
        total += elapsed;
        elapsed += durations[index];
    }
    return total;
}

int main()
{
    constexpr int capacity = 100;
    int durations[capacity], customers[capacity];
    int size;
    cout << "Enter number of customers: ";
    if (!(cin >> size) || size < 1 || size > capacity)
    {
        cerr << "Enter a customer count from 1 to 100.\n";
        return 1;
    }

    cout << "Enter job durations:\n";
    for (int index = 0; index < size; ++index)
    {
        cout << "Customer " << index + 1 << ": ";
        if (!(cin >> durations[index]) || durations[index] < 0)
        {
            cerr << "Job duration must be a nonnegative integer.\n";
            return 1;
        }
        // Keep the original one-based customer number alongside each duration so sorting does
        // not renumber the customers.
        customers[index] = index + 1;
    }

    arrangeJobs(durations, customers, size);
    cout << "Order of service (Customer IDs):";
    for (int index = 0; index < size; ++index)
        cout << " C" << customers[index];
    cout << "\nMinimum Total Waiting Time: " << totalWaitTime(durations, size) << '\n';
}
