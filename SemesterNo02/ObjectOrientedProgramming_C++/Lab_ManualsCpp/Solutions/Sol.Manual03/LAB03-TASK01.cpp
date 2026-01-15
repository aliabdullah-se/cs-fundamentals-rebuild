#include <algorithm>
#include <iostream>
#include <limits>
#include <memory>
using namespace std;

void resizeInventory(unique_ptr<int[]> &items, int count, int newCapacity)
{
    auto resized = make_unique<int[]>(newCapacity);
    // Copy the active item codes. The caller has checked that they fit the new capacity.
    copy_n(items.get(), count, resized.get());
    // Install the new array. The local pointer releases the previous array when it leaves scope.
    items.swap(resized);
}

void display(const int items[], int count, int capacity)
{
    cout << "Inventory (" << count << '/' << capacity << "): [";
    for (int index = 0; index < count; ++index)
    {
        if (index > 0)
            cout << ", ";
        cout << items[index];
    }
    cout << "]\n";
}

int main()
{
    int capacity;
    cout << "Enter the inventory capacity: ";
    if (!(cin >> capacity) || capacity <= 0)
    {
        cerr << "Inventory capacity must be positive.\n";
        return 1;
    }

    auto items = make_unique<int[]>(capacity);
    int count = 0;
    cout << "Enter " << capacity << " item codes (0 for an empty slot): ";
    for (int index = 0; index < capacity; ++index)
    {
        int item;
        if (!(cin >> item))
        {
            cerr << "Expected an integer item code.\n";
            return 1;
        }
        // A zero marks a vacancy. Advance count only for real items so the occupied prefix
        // stays contiguous.
        if (item != 0)
            items[count++] = item;
    }

    while (true)
    {
        display(items.get(), count, capacity);
        cout << "Choose 1 add, 2 remove, 3 grow, 4 shrink, or -1 exit: ";
        int choice;
        if (!(cin >> choice))
            return cin.eof() ? 0 : 1;
        if (choice == -1)
            return 0;

        if (choice == 1)
        {
            int item;
            cout << "Enter the item code: ";
            if (!(cin >> item))
                return 1;
            if (item == 0)
            {
                cout << "Zero represents an empty slot.\n";
                continue;
            }
            if (count == capacity)
            {
                // Reject a full inventory at the integer limit before adding one to the
                // capacity.
                if (capacity == numeric_limits<int>::max())
                {
                    cout << "Inventory has reached its maximum capacity.\n";
                    continue;
                }
                const int newCapacity = capacity + 1;
                resizeInventory(items, count, newCapacity);
                capacity = newCapacity;
            }
            items[count++] = item;
        }
        else if (choice == 2)
        {
            if (count == 0)
                cout << "Inventory is empty.\n";
            else
                // Reducing the logical length makes the last slot available for the next
                // insertion without reallocating storage.
                --count;
        }
        else if (choice == 3 || choice == 4)
        {
            int newCapacity;
            if (choice == 3)
            {
                cout << "Enter a larger capacity: ";
                if (!(cin >> newCapacity))
                    return 1;
                if (newCapacity <= capacity)
                {
                    cout << "New capacity must be larger.\n";
                    continue;
                }
            }
            else
            {
                int reduction;
                cout << "Enter how many slots to remove: ";
                if (!(cin >> reduction))
                    return 1;
                if (reduction <= 0 || reduction >= capacity || reduction > capacity - count)
                {
                    cout << "Shrink must leave room for all items and at least one slot.\n";
                    continue;
                }
                newCapacity = capacity - reduction;
            }
            resizeInventory(items, count, newCapacity);
            capacity = newCapacity;
        }
        else
            cout << "Unknown choice.\n";
    }
}
