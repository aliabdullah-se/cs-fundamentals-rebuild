#include <iostream>
#include <iomanip>
#include <string>
#include <stdexcept>
using namespace std;

/*
  As Required i am doing it like 10,000 towns means a 10,000 x 10,000 matrix, so 100,000,000 cells
  (around 400 MB if each one is a 4 byte int). Each town has about 4 roads, so only
  about 40,000 cells are non-zero. That is 0.04%, which means roughly 99.96% of the
  matrix is just zeros. An adjacency list would only store the 40,000 real entries.
*/

class RouteMap {
private:
    int** adj;      // n x n matrix, adj[u][v] = km, 0 means no road
    int n;          // number of cities
    string* cities; // cities[i] = name of city i

    bool validCity(int u) const {
        return u >= 0 && u < n;
    }

public:
    // O(V^2) because every cell has to be set to 0
    RouteMap(int n, const string names[]) {
        if (n < 0 || (n > 0 && names == nullptr))
            throw invalid_argument("Provide names for a nonnegative city count");
        this->n = n;
        adj = new int*[n];
        cities = new string[n];
        for (int i = 0; i < n; i++) {
            adj[i] = new int[n];
            for (int j = 0; j < n; j++)
                adj[i][j] = 0;
            cities[i] = names[i];
        }
    }

    RouteMap(const RouteMap &) = delete;
    RouteMap &operator=(const RouteMap &) = delete;

    // O(V)
    ~RouteMap() {
        for (int i = 0; i < n; i++)
            delete[] adj[i];
        delete[] adj;
        delete[] cities;
    }

    // O(1)
    // Zero represents a missing road in the matrix, so stored road lengths must be positive.
    bool addRoad(int u, int v, int km) {
        // Zero denotes a missing road, so accepting a zero-length edge would
        // make it indistinguishable from an unused matrix cell.
        if (!validCity(u) || !validCity(v) || u == v || km <= 0 || adj[u][v] != 0)
            return false;
        // roads work both ways so both cells get the km
        adj[u][v] = km;
        adj[v][u] = km;
        return true;
    }

    // O(1)
    bool removeRoad(int u, int v) {
        if (!validCity(u) || !validCity(v) || u == v || adj[u][v] == 0)
            return false;
        adj[u][v] = 0;
        adj[v][u] = 0;
        return true;
    }

    // O(1)
    bool hasRoad(int u, int v) const {
        if (!validCity(u) || !validCity(v))
            return false;
        return adj[u][v] != 0;
    }

    // O(1)
    int distance(int u, int v) const {
        if (!hasRoad(u, v))
            return -1;
        return adj[u][v];
    }

    // O(V), just counts the non-zero cells in the row
    int degree(int u) const {
        if (!validCity(u))
            return 0;
        int count = 0;
        for (int j = 0; j < n; j++)
            if (adj[u][j] != 0)
                count++;
        return count;
    }

    // O(V)
    void neighbours(int u) const {
        if (!validCity(u)) {
            cout << "Invalid city" << endl;
            return;
        }
        cout << cities[u] << ":";
        for (int j = 0; j < n; j++)
            if (adj[u][j] != 0)
                cout << " " << cities[j] << "(" << adj[u][j] << ")";
        cout << endl;
    }

    // O(V^2), degree is calculated for every city
    string busiestCity() const {
        if (n == 0)
            return "";
        int best = 0;
        int bestDegree = degree(0);
        for (int i = 1; i < n; i++) {
            int d = degree(i);
            // strictly greater so that on a tie the smaller index stays
            if (d > bestDegree) {
                best = i;
                bestDegree = d;
            }
        }
        return cities[best];
    }

    // O(k)
    long long tripLength(const int route[], int k) const {
        if (k < 0 || (k > 0 && (route == nullptr || !validCity(route[0]))))
            return -1;
        long long total = 0;
        // A route of k cities has k - 1 legs when k is positive. Both an empty trip and a
        // single valid stop cost zero.
        for (int i = 1; i < k; ++i) {
            const int d = distance(route[i - 1], route[i]);
            if (d == -1)
                return -1;
            total += d;
        }
        return total;
    }

    void display() const {
        cout << setw(4) << " ";
        for (int j = 0; j < n; j++) cout << setw(5) << j;
        cout << endl;
        for (int i = 0; i < n; i++) {
            cout << setw(4) << i;
            for (int j = 0; j < n; j++) cout << setw(5) << adj[i][j];
            cout << endl;
        }
    }
};

int main() {
    string names[] = { "Lahore", "Islamabad", "Faisalabad", "Multan", "Sialkot", "Gujranwala" };
    RouteMap map(6, names);

    map.addRoad(0, 1, 375);
    map.addRoad(0, 2, 180);
    map.addRoad(0, 3, 340);
    map.addRoad(0, 5, 80);
    map.addRoad(4, 5, 55);
    map.addRoad(1, 5, 290);
    map.addRoad(2, 3, 240);
    map.display();

    cout << endl << "neighbours(0):" << endl;
    map.neighbours(0);

    cout << boolalpha;
    cout << endl << "hasRoad(4,5): " << map.hasRoad(4, 5) << endl;
    cout << "hasRoad(3,4): " << map.hasRoad(3, 4) << endl;

    cout << "distance(2,3): " << map.distance(2, 3) << endl;
    cout << "distance(1,3): " << map.distance(1, 3) << endl;

    cout << "degree(0): " << map.degree(0) << endl;
    cout << "degree(4): " << map.degree(4) << endl;

    cout << "addRoad(1,0,400): " << map.addRoad(1, 0, 400) << " (the road already exists)" << endl;
    cout << "addRoad(2,2,10): " << map.addRoad(2, 2, 10) << " (same city)" << endl;

    cout << "busiestCity(): " << map.busiestCity() << endl;

    int trip1[] = { 4, 5, 0, 2, 3 };
    int trip2[] = { 4, 0, 3 };
    cout << "tripLength({4,5,0,2,3}, 5): " << map.tripLength(trip1, 5) << endl;
    cout << "tripLength({4,0,3}, 3): " << map.tripLength(trip2, 3) << " (no road Sialkot - Lahore)" << endl;

    cout << "removeRoad(0,3): " << map.removeRoad(0, 3) << endl;
    cout << "removeRoad(3,0): " << map.removeRoad(3, 0) << endl;
    cout << "degree(3): " << map.degree(3) << endl;
    map.neighbours(3);

    return 0;
}
