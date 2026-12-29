// Recurrsion:

#include <iostream>
using namespace std;

int countdown(int n)
{
    if (n == 0)
    {
        return 0;
    }

    return countdown(n - 1);
}

int main()
{

    int count = countdown(3);
    cout << count;
    system("pause");
    return 0;
}