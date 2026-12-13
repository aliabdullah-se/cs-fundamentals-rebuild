#include <iostream>
#include <vector>
using namespace std;

void printVector(const char *label, const vector<int> &values)
{
    cout << label;
    for (int value : values)
        cout << ' ' << value;
    cout << '\n';
}

int main()
{
    vector<int> values;
    values.push_back(10);
    values.push_back(20);
    values.push_back(30);
    values.push_back(40);
    values.push_back(60);
    values.push_back(90);
    printVector("Appended:", values);

    const vector<int> filled(5, -999);
    printVector("Filled:", filled);

    const vector<int> listed = {1, 2, 3, 4, 5};
    printVector("Initializer list:", listed);

    const vector<int> copy(values);
    values[0] = 99;
    printVector("Independent copy:", copy);
}
