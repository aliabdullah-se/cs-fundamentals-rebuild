#include <iostream>
using namespace std;

void swap(int &a, int &b)
{
    // The algorithm temporarily stores the sum in a, so it must fit in an int.
    // The parameters must refer to different integers. If both names
    // alias the same object, the first subtraction clears that object.
    a = a + b;
    b = a - b;
    a = a - b;
    cout << endl;
    cout << "Swapping Done" << endl;
    cout << endl;
}

int main()
{
    int first, second;
    cout << "This is a swapping Function Program" << endl;

    cout << "Enter First Number" << endl;
    cin >> first;

    cout << "Enter Second Number" << endl;
    cin >> second;

    cout << "Before Swapping: " << endl;

    cout << "First Number: " << first << " " << "Second Number: " << second << endl;

    swap(first, second);

    cout << "After Swapping: " << endl;

    cout << "First Number: " << first << " " << "Second Number: " << second << endl;

    system("pause");
    return 0;
}