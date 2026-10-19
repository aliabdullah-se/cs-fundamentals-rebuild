#include <algorithm>
#include <iostream>
#include <limits>
#include <memory>
#include <string>
#include <utility>
#include <vector>
using namespace std;

int main()
{
    int size;
    cout << "Enter number of items: ";
    if (!(cin >> size) || size <= 0)
    {
        cerr << "Item count must be positive.\n";
        return 1;
    }

    // Finish the count line before reading complete item names with getline.
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    vector<unique_ptr<char[]>> items;
    items.reserve(size);
    for (int index = 0; index < size; ++index)
    {
        string name;
        cout << "Enter name of item " << index + 1 << ": ";
        if (!getline(cin, name) || name.empty())
        {
            cerr << "Each item needs a name.\n";
            return 1;
        }

        // Copy the trailing null so the stored name can be printed as a C string.
        auto item = make_unique<char[]>(name.size() + 1);
        copy_n(name.c_str(), name.size() + 1, item.get());
        // Moving the unique pointer transfers the buffer to the vector. The
        // characters survive the end of this iteration without another copy.
        items.push_back(move(item));
    }

    cout << "Items in Array:\n";
    for (const auto &item : items)
        cout << item.get() << '\n';
}
