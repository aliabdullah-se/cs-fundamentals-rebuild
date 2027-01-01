// Lab 11 - Task 4 (Take Home): Gift Voucher (Finding a Pair with a Hash Table)
#include <iostream>
#include <limits>
#include <stdexcept>
using namespace std;

struct MapNode {
    int key;     // price
    int value;   // index of that price in the array
    MapNode* next;
    MapNode(int k, int v) : key(k), value(v), next(nullptr) {}
};

class IntMap {
private:
    MapNode** table;
    int tableSize;
    // works for negative keys too
    int hashFunc(int key) const {
        const int remainder = key % tableSize;
        return remainder < 0 ? remainder + tableSize : remainder;
    }
public:
    IntMap(int size);
    ~IntMap();
    IntMap(const IntMap &) = delete;
    IntMap &operator=(const IntMap &) = delete;
    void insert(int key, int value);          // insert at the head of the chain
    bool search(int key, int& value) const;   // true if found, value = stored index
};

// Returns true and sets first < second if two items add up to the voucher.
bool findPair(const int prices[], int n, int voucher, int& first, int& second);

// Time: O(tableSize) average and worst
IntMap::IntMap(int size) {
    // Zero buckets would make the remainder in hashFunc undefined, even for a single
    // insertion.
    if (size <= 0)
        throw invalid_argument("Hash table requires a positive bucket count");
    tableSize = size;
    table = new MapNode*[tableSize];
    for (int i = 0; i < tableSize; i++)
        table[i] = nullptr;
}

// Time: O(tableSize + n) average and worst
IntMap::~IntMap() {
    for (int i = 0; i < tableSize; i++) {
        MapNode* cur = table[i];
        while (cur != nullptr) {
            MapNode* temp = cur;
            // Advance the traversal before freeing the current node so the next link is still
            // readable.
            cur = cur->next;
            delete temp;
        }
    }
    delete[] table;
}

// Time: O(1) average and worst (no duplicate check, new node goes to the head)
void IntMap::insert(int key, int value) {
    int index = hashFunc(key);
    MapNode* newNode = new MapNode(key, value);
    // Insert at the head of a chain. If a price repeats, lookup encounters its most recent
    // index first.
    newNode->next = table[index];
    table[index] = newNode;
}

// Time: O(1) average, O(n) worst (all keys in one chain)
bool IntMap::search(int key, int& value) const {
    MapNode* cur = table[hashFunc(key)];
    while (cur != nullptr) {
        if (cur->key == key) {
            // Write the output only on a match. A failed search leaves the caller's index
            // unchanged.
            value = cur->value;
            return true;
        }
        cur = cur->next;
    }
    return false;
}

// Think about it:
// search comes before insert in every step, so when item j looks for need = voucher - prices[j],
// the table only holds items 0 .. j-1. Item j itself is not in the table yet, so it can never be
// matched with itself. Example: prices {500, 750, 500}, voucher 1000. For j = 0, need = 500,
// which is the item's own price. If insert came first, the search would find index 0 and wrongly
// report the pair (0, 0). Because search comes first, the table is empty, nothing is found, and
// 500 is inserted afterwards. Only at j = 2 the earlier 500 (index 0) is found, giving the
// valid pair (0, 2). The matching item always has a smaller index, so first < second holds.
//
// Time complexity of findPair: one pass over n items, each doing one search and one insert,
// so O(n) on average. Worst case O(n^2) if every price lands in the same chain.
// Space: O(n) for the hash table.
bool findPair(const int prices[], int n, int voucher, int& first, int& second) {
    if (prices == nullptr || n < 2)
        return false;

    IntMap map(n);
    for (int j = 0; j < n; j++) {
        // Compute the difference in long long before checking its range. An out-of-range
        // complement cannot match any int in the map.
        const long long need = 1LL * voucher - prices[j];
        int i;
        if (need >= numeric_limits<int>::min() && need <= numeric_limits<int>::max() &&
            map.search(static_cast<int>(need), i)) {
            first = i;
            second = j;
            return true;
        }
        map.insert(prices[j], j);
    }
    return false;
}

// Prints the result in the format required by the lab manual.
void show(const int prices[], int n, int voucher) {
    int first, second;
    if (findPair(prices, n, voucher, first, second))
        cout << "Buy item " << first << " (Rs. " << prices[first] << ") and item "
             << second << " (Rs. " << prices[second] << ")" << endl;
    else
        cout << "No two items match the voucher" << endl;
}

int main() {
    int prices[5] = {1200, 450, 800, 1550, 300};
    cout << "prices {1200, 450, 800, 1550, 300}" << endl;
    cout << "voucher 2000: "; show(prices, 5, 2000);
    cout << "voucher 1100: "; show(prices, 5, 1100);
    cout << "voucher 5000: "; show(prices, 5, 5000);

    int prices2[3] = {500, 750, 500};
    cout << "prices {500, 750, 500}, voucher 1000: "; show(prices2, 3, 1000);

    int prices3[1] = {900};
    cout << "prices {900}, voucher 900: "; show(prices3, 1, 900);
    return 0;
}