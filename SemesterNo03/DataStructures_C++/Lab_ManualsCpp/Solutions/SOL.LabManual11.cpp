#include <iostream>
#include <cstring>
#include <cstdlib>
using namespace std;

const int NAME_LENGTH = 100;

// Task 1: Library card registry using separate chaining
struct Node {
    int cardNo;
    char name[NAME_LENGTH];
    Node* next;

    Node(int card, const char* memberName) {
        cardNo = card;
        strncpy(name, memberName, NAME_LENGTH - 1);
        name[NAME_LENGTH - 1] = '\0';
        next = nullptr;
    }
};

class HashTable {
private:
    Node** table;
    int tableSize;
    int count;

    int hashFunc(int key) const {
        return ((key % tableSize) + tableSize) % tableSize;
    }

public:
    HashTable(int size) {
        tableSize = size > 0 ? size : 1;
        count = 0;
        table = new Node*[tableSize];
        for (int i = 0; i < tableSize; i++)
            table[i] = nullptr;
    }

    ~HashTable() {
        for (int i = 0; i < tableSize; i++) {
            Node* current = table[i];
            while (current != nullptr) {
                Node* nextNode = current->next;
                delete current;
                current = nextNode;
            }
        }
        delete[] table;
    }

    // Average O(1), worst O(n)
    bool search(int cardNo, char name[]) const {
        int index = hashFunc(cardNo);
        Node* current = table[index];
        while (current != nullptr) {
            if (current->cardNo == cardNo) {
                // The output buffer must hold a complete stored name, including its
                // terminating null byte.
                strcpy(name, current->name);
                return true;
            }
            current = current->next;
        }
        return false;
    }

    // Average O(1), worst O(n)
    bool insert(int cardNo, const char* name) {
        char oldName[NAME_LENGTH];
        // Check the card number before allocating so duplicate registration cannot change the
        // size or the current name.
        if (search(cardNo, oldName))
            return false;

        int index = hashFunc(cardNo);
        Node* newNode = new Node(cardNo, name);
        newNode->next = table[index];
        table[index] = newNode;
        count++;
        return true;
    }

    // Average O(1), worst O(n)
    bool remove(int cardNo) {
        int index = hashFunc(cardNo);
        Node* current = table[index];
        Node* previous = nullptr;

        while (current != nullptr) {
            if (current->cardNo == cardNo) {
                // When the first node matches, the bucket itself holds the link that must be
                // updated.
                if (previous == nullptr)
                    table[index] = current->next;
                else
                    previous->next = current->next;
                delete current;
                count--;
                return true;
            }
            previous = current;
            current = current->next;
        }
        return false;
    }

    int size() const {
        return count;
    }

    void display() const {
        for (int i = 0; i < tableSize; i++) {
            cout << "[" << i << "]";
            Node* current = table[i];
            while (current != nullptr) {
                cout << " -> (" << current->cardNo << ", " << current->name << ")";
                current = current->next;
            }
            cout << '\n';
        }
    }

    HashTable(const HashTable&) = delete;
    HashTable& operator=(const HashTable&) = delete;
};

// Task 2: Parking lot using linear and quadratic probing
enum State { EMPTY, OCCUPIED, DELETED };

struct Slot {
    int plate;
    State state;

    Slot() : plate(0), state(EMPTY) {}
};

class ParkingLot {
private:
    Slot* slots;
    int capacity;
    int count;
    bool quadratic;

    int hashFunc(int plate) const {
        // Normalize the remainder twice so negative plate numbers also map into the array.
        return ((plate % capacity) + capacity) % capacity;
    }

    int probe(int home, int i) const {
        // Widen before squaring the probe count. Applying the modulus afterward cannot repair
        // an overflowing int product.
        long long distance = quadratic ? 1LL * i * i : i;
        return (int)((home + distance) % capacity);
    }

public:
    ParkingLot(int size, bool useQuadratic = false) {
        // The minimum capacity also keeps both the bucket modulus and the load-factor divisor
        // nonzero.
        capacity = size > 0 ? size : 1;
        count = 0;
        quadratic = useQuadratic;
        slots = new Slot[capacity];
    }

    ~ParkingLot() {
        delete[] slots;
    }

    // Average O(1), worst O(capacity)
    int find(int plate) const {
        int home = hashFunc(plate);
        for (int i = 0; i < capacity; i++) {
            int index = probe(home, i);
            // Only a never-used slot ends the search. A car displaced by a collision may still
            // be farther along the probe sequence after another car leaves.
            if (slots[index].state == EMPTY)
                return -1;
            if (slots[index].state == OCCUPIED && slots[index].plate == plate)
                return index;
        }
        return -1;
    }

    // Average O(1), worst O(capacity)
    int park(int plate) {
        if (count == capacity || find(plate) != -1)
            return -1;

        int home = hashFunc(plate);
        for (int i = 0; i < capacity; i++) {
            int index = probe(home, i);
            if (slots[index].state != OCCUPIED) {
                slots[index].plate = plate;
                slots[index].state = OCCUPIED;
                count++;
                return index;
            }
        }
        return -1;
    }

    // Average O(1), worst O(capacity)
    bool leave(int plate) {
        int index = find(plate);
        if (index == -1)
            return false;
        slots[index].state = DELETED;
        count--;
        return true;
    }

    double loadFactor() const {
        // Count parked vehicles only. A deleted slot can lengthen a search without increasing
        // this ratio.
        return (double)count / capacity;
    }

    void display() const {
        for (int i = 0; i < capacity; i++) {
            cout << "Slot " << i << ": ";
            if (slots[i].state == OCCUPIED)
                cout << slots[i].plate;
            else if (slots[i].state == DELETED)
                cout << "(left)";
            else
                cout << "-";
            cout << '\n';
        }
    }

    ParkingLot(const ParkingLot&) = delete;
    ParkingLot& operator=(const ParkingLot&) = delete;
};

// If a deleted slot were marked EMPTY, later cars could not be found.
// For example, find(6603) would return -1 after removing 2954.
// With quadratic probing and capacity 11, car 1113 parks at slot 7.

// Task 3: Election vote counter using string hashing on char arrays
struct VoteNode {
    char name[NAME_LENGTH];
    int votes;
    VoteNode* next;

    VoteNode(const char* candidate) {
        strncpy(name, candidate, NAME_LENGTH - 1);
        // A full-width source may leave strncpy without a terminator. Reserve the final byte
        // for it.
        name[NAME_LENGTH - 1] = '\0';
        votes = 1;
        next = nullptr;
    }
};

class VoteCounter {
private:
    VoteNode** table;
    int tableSize;

    int hashFunc(const char* name) const {
        int h = 0;
        for (int i = 0; name[i] != '\0'; i++)
            // Interpret each byte as unsigned so the contribution of a high-bit character is
            // independent of plain char signedness.
            h = (h * 31 + (unsigned char)name[i]) % tableSize;
        return h;
    }

public:
    VoteCounter(int size) {
        tableSize = size > 0 ? size : 1;
        table = new VoteNode*[tableSize];
        for (int i = 0; i < tableSize; i++)
            table[i] = nullptr;
    }

    ~VoteCounter() {
        for (int i = 0; i < tableSize; i++) {
            VoteNode* current = table[i];
            while (current != nullptr) {
                VoteNode* nextNode = current->next;
                delete current;
                current = nextNode;
            }
        }
        delete[] table;
    }

    // Average O(1), worst O(n), plus string length
    void addVote(const char* name) {
        int index = hashFunc(name);
        VoteNode* current = table[index];
        while (current != nullptr) {
            // The bucket only narrows the search. Compare complete names so candidates whose
            // hashes collide keep separate totals.
            if (strcmp(current->name, name) == 0) {
                current->votes++;
                return;
            }
            current = current->next;
        }
        // A new node starts with one vote in its constructor. Only existing candidates need an
        // increment.
        VoteNode* newNode = new VoteNode(name);
        newNode->next = table[index];
        table[index] = newNode;
    }

    // Average O(1), worst O(n), plus string length
    int getVotes(const char* name) const {
        int index = hashFunc(name);
        VoteNode* current = table[index];
        while (current != nullptr) {
            if (strcmp(current->name, name) == 0)
                return current->votes;
            current = current->next;
        }
        // A lookup for an unknown candidate returns zero without creating a ballot entry.
        return 0;
    }

    // O(tableSize + candidates), excluding name comparison time
    const char* winner() const {
        const char* bestName = "";
        int mostVotes = 0;
        for (int i = 0; i < tableSize; i++) {
            VoteNode* current = table[i];
            while (current != nullptr) {
                // On equal totals, lexical name order decides the winner independently of
                // bucket traversal order.
                if (current->votes > mostVotes ||
                    (current->votes == mostVotes && strcmp(current->name, bestName) < 0)) {
                    mostVotes = current->votes;
                    // The returned name belongs to the winning node. Copy it if it must
                    // outlive the counter.
                    bestName = current->name;
                }
                current = current->next;
            }
        }
        return bestName;
    }

    void display() const {
        for (int i = 0; i < tableSize; i++) {
            cout << "[" << i << "]";
            VoteNode* current = table[i];
            while (current != nullptr) {
                cout << " -> (" << current->name << ", " << current->votes << ")";
                current = current->next;
            }
            cout << '\n';
        }
    }

    VoteCounter(const VoteCounter&) = delete;
    VoteCounter& operator=(const VoteCounter&) = delete;
};

// Task 4: Gift voucher pair finder using an integer hash map
struct MapNode {
    int key;
    int value;
    MapNode* next;

    MapNode(int k, int v) : key(k), value(v), next(nullptr) {}
};

class IntMap {
private:
    MapNode** table;
    int tableSize;

    int hashFunc(int key) const {
        return ((key % tableSize) + tableSize) % tableSize;
    }

public:
    IntMap(int size) {
        tableSize = size > 0 ? size : 1;
        table = new MapNode*[tableSize];
        for (int i = 0; i < tableSize; i++)
            table[i] = nullptr;
    }

    ~IntMap() {
        for (int i = 0; i < tableSize; i++) {
            MapNode* current = table[i];
            while (current != nullptr) {
                MapNode* nextNode = current->next;
                delete current;
                current = nextNode;
            }
        }
        delete[] table;
    }

    // O(1)
    void insert(int key, int value) {
        int index = hashFunc(key);
        MapNode* newNode = new MapNode(key, value);
        // Linking at the head makes the newest index for a repeated price the first match on
        // the next search.
        newNode->next = table[index];
        table[index] = newNode;
    }

    // Average O(1), worst O(n)
    bool search(int key, int& value) const {
        int index = hashFunc(key);
        MapNode* current = table[index];
        while (current != nullptr) {
            if (current->key == key) {
                value = current->value;
                return true;
            }
            current = current->next;
        }
        return false;
    }

    IntMap(const IntMap&) = delete;
    IntMap& operator=(const IntMap&) = delete;
};

// Search before insert prevents using the same item twice.
// Average O(n), worst O(n*n) if too many prices collide.
bool findPair(const int prices[], int n, int voucher, int& first, int& second) {
    IntMap map(2 * n + 1);
    for (int j = 0; j < n; j++) {
        // This version computes the complement in int. Its inputs must keep voucher minus
        // price within that range.
        int need = voucher - prices[j];
        int i;
        if (map.search(need, i)) {
            first = i;
            second = j;
            return true;
        }
        map.insert(prices[j], j);
    }
    return false;
}

int readInt(const char* message) {
    int value;
    while (true) {
        cout << message;
        if (cin >> value)
            return value;
        if (cin.eof())
            exit(0);
        cout << "Enter a valid number.\n";
        cin.clear();
        cin.ignore(10000, '\n');
    }
}

void readName(const char* message, char name[]) {
    cout << message;
    cin >> ws;
    cin.getline(name, NAME_LENGTH);
    if (cin.fail()) {
        cin.clear();
        cin.ignore(10000, '\n');
    }
}

void libraryMenu(HashTable& library) {
    int choice;
    do {
        cout << "\nLibrary Card Registry\n"
             << "1. Add member\n2. Search member\n3. Remove member\n"
             << "4. Display table\n5. Member count\n0. Back\n";
        choice = readInt("Choice: ");
        if (choice == 1) {
            int card = readInt("Card number: ");
            char name[NAME_LENGTH];
            readName("Member name: ", name);
            cout << (library.insert(card, name) ? "Member added.\n" : "Card already exists.\n");
        } else if (choice == 2) {
            int card = readInt("Card number: ");
            char name[NAME_LENGTH];
            if (library.search(card, name))
                cout << "Found: " << name << '\n';
            else
                cout << "Member not found.\n";
        } else if (choice == 3) {
            int card = readInt("Card number: ");
            cout << (library.remove(card) ? "Member removed.\n" : "Member not found.\n");
        } else if (choice == 4) {
            library.display();
        } else if (choice == 5) {
            cout << "Total members: " << library.size() << '\n';
        } else if (choice != 0) {
            cout << "Invalid choice.\n";
        }
    } while (choice != 0);
}

void parkingMenu(ParkingLot& lot, const char* method) {
    int choice;
    do {
        cout << "\nParking Lot (" << method << ")\n"
             << "1. Park car\n2. Find car\n3. Car leaves\n"
             << "4. Display slots\n5. Load factor\n0. Back\n";
        choice = readInt("Choice: ");
        if (choice == 1) {
            int plate = readInt("Plate number: ");
            int slot = lot.park(plate);
            if (slot == -1)
                cout << "Car already parked or no available slot in probe sequence.\n";
            else
                cout << "Parked at slot " << slot << '\n';
        } else if (choice == 2) {
            int plate = readInt("Plate number: ");
            cout << "Slot: " << lot.find(plate) << '\n';
        } else if (choice == 3) {
            int plate = readInt("Plate number: ");
            cout << (lot.leave(plate) ? "Car left the lot.\n" : "Car not found.\n");
        } else if (choice == 4) {
            lot.display();
        } else if (choice == 5) {
            cout << "Load factor: " << lot.loadFactor() << '\n';
        } else if (choice != 0) {
            cout << "Invalid choice.\n";
        }
    } while (choice != 0);
}

void electionMenu(VoteCounter& election) {
    int choice;
    do {
        cout << "\nElection Vote Counter\n"
             << "1. Add vote\n2. Get candidate votes\n3. Show winner\n"
             << "4. Display table\n0. Back\n";
        choice = readInt("Choice: ");
        if (choice == 1) {
            char name[NAME_LENGTH];
            readName("Candidate name: ", name);
            election.addVote(name);
            cout << "Vote recorded.\n";
        } else if (choice == 2) {
            char name[NAME_LENGTH];
            readName("Candidate name: ", name);
            cout << "Votes: " << election.getVotes(name) << '\n';
        } else if (choice == 3) {
            const char* name = election.winner();
            if (name[0] == '\0')
                cout << "No votes yet.\n";
            else
                cout << "Winner: " << name << '\n';
        } else if (choice == 4) {
            election.display();
        } else if (choice != 0) {
            cout << "Invalid choice.\n";
        }
    } while (choice != 0);
}

void showVoucherResult(const int prices[], int n, int voucher) {
    int first, second;
    if (findPair(prices, n, voucher, first, second)) {
        cout << "Buy item " << first << " (Rs. " << prices[first] << ") and item " << second
             << " (Rs. " << prices[second] << ")\n";
    } else {
        cout << "No two items match the voucher\n";
    }
}

void voucherMenu() {
    int n = readInt("Number of items: ");
    if (n <= 0) {
        cout << "Enter at least one item.\n";
        return;
    }
    int* prices = new int[n];
    for (int i = 0; i < n; i++) {
        cout << "Item " << i << " - ";
        prices[i] = readInt("Price: ");
    }
    int voucher = readInt("Voucher amount: ");
    showVoucherResult(prices, n, voucher);
    delete[] prices;
}

void runManualExamples() {
    cout << "\nTask 1: Library Card Registry\n";
    HashTable library(7);
    library.insert(1015, "Ali");
    library.insert(1030, "Sara");
    library.insert(1040, "Hamza");
    library.insert(1022, "Zara");
    library.insert(1005, "Bilal");
    library.insert(1009, "Noor");
    library.insert(1020, "Usman");
    library.display();

    char name[NAME_LENGTH];
    cout << "search(1005): " << (library.search(1005, name) ? name : "not found") << '\n';
    cout << "search(1012): " << (library.search(1012, name) ? name : "not found") << '\n';
    cout << boolalpha;
    cout << "insert(1022, Omar): " << library.insert(1022, "Omar") << '\n';
    cout << "remove(1015): " << library.remove(1015) << '\n';
    cout << "remove(1015) again: " << library.remove(1015) << '\n';
    cout << "size(): " << library.size() << '\n';

    int plates[] = {4523, 7813, 2954, 6603, 1289, 3310};
    cout << "\nTask 2(a): Linear Probing\nSlots given: ";
    ParkingLot linear(10);
    for (int i = 0; i < 6; i++)
        cout << linear.park(plates[i]) << ' ';
    cout << "\nloadFactor(): " << linear.loadFactor() << '\n';
    cout << "find(6603): " << linear.find(6603) << '\n';
    cout << "leave(2954): " << linear.leave(2954) << '\n';
    cout << "find(6603): " << linear.find(6603) << '\n';
    cout << "find(2954): " << linear.find(2954) << '\n';
    cout << "park(5074): " << linear.park(5074) << '\n';
    cout << "park(4523): " << linear.park(4523) << '\n';
    cout << "loadFactor(): " << linear.loadFactor() << '\n';

    cout << "\nTask 2(b): Quadratic Probing (capacity 10)\nSlots given: ";
    ParkingLot quadratic(10, true);
    for (int i = 0; i < 6; i++)
        cout << quadratic.park(plates[i]) << ' ';
    cout << "\nfind(6603): " << quadratic.find(6603) << '\n';
    cout << "park(8843): " << quadratic.park(8843) << '\n';
    cout << "park(9993): " << quadratic.park(9993) << '\n';
    cout << "park(1113): " << quadratic.park(1113) << '\n';
    cout << "loadFactor(): " << quadratic.loadFactor() << '\n';

    ParkingLot primeLot(11, true);
    for (int i = 0; i < 6; i++)
        primeLot.park(plates[i]);
    primeLot.park(8843);
    primeLot.park(9993);
    cout << "Quadratic capacity 11, park(1113): " << primeLot.park(1113) << '\n';

    cout << "\nTask 3: Election Vote Counter\n";
    VoteCounter election(5);
    const char* votes[] = {"Ayesha", "Bilal",  "Ayesha", "Hira",  "Bilal",
                           "Ayesha", "Danish", "Hira",   "Bilal", "Ayesha"};
    for (int i = 0; i < 10; i++)
        election.addVote(votes[i]);
    election.display();
    cout << "getVotes(Ayesha): " << election.getVotes("Ayesha") << '\n';
    cout << "getVotes(Zain): " << election.getVotes("Zain") << '\n';
    cout << "winner(): " << election.winner() << '\n';

    VoteCounter tie(5);
    tie.addVote("Sana");
    tie.addVote("Omar");
    tie.addVote("Omar");
    tie.addVote("Sana");
    cout << "Tie winner: " << tie.winner() << '\n';

    cout << "\nTask 4: Gift Voucher\n";
    int prices1[] = {1200, 450, 800, 1550, 300};
    showVoucherResult(prices1, 5, 2000);
    showVoucherResult(prices1, 5, 1100);
    showVoucherResult(prices1, 5, 5000);
    int prices2[] = {500, 750, 500};
    showVoucherResult(prices2, 3, 1000);
    int prices3[] = {900};
    showVoucherResult(prices3, 1, 900);
}

int main() {
    HashTable library(7);
    ParkingLot linear(10);
    ParkingLot quadratic(10, true);
    VoteCounter election(5);

    int choice;
    do {
        cout << "\nData Structures Lab 11 - Hash Tables (No STL)\n"
             << "1. Library card registry\n"
             << "2. Parking lot (linear probing)\n"
             << "3. Parking lot (quadratic probing)\n"
             << "4. Election vote counter\n"
             << "5. Gift voucher pair finder\n"
             << "6. Run all manual examples\n"
             << "0. Exit\n";
        choice = readInt("Choice: ");

        switch (choice) {
            case 1:
                libraryMenu(library);
                break;
            case 2:
                parkingMenu(linear, "Linear Probing");
                break;
            case 3:
                parkingMenu(quadratic, "Quadratic Probing");
                break;
            case 4:
                electionMenu(election);
                break;
            case 5:
                voucherMenu();
                break;
            case 6:
                runManualExamples();
                break;
            case 0:
                cout << "Goodbye!\n";
                break;
            default:
                cout << "Invalid choice.\n";
        }
    } while (choice != 0);
    return 0;
}