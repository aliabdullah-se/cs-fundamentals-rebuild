#include <iostream>
using namespace std;

int main()
{
    int firstnum, secnum, sum = 0;

    cout << "Enter the First Num" << endl;

    cin >> firstnum;

    cout << "Enter the Sec Num" << endl;

    cin >> secnum;

    sum = firstnum + secnum;

    cout << "The Sum Of Both Integers is : " << sum << endl;

    // Try two equal inputs. Their printed addresses still differ because
    // the variables have separate storage even when their values match.
    cout << "The Addresses of both variables is: " << endl;

    // The address-of operator supplies each variable's storage location to the output stream.
    cout << "Address of firstnum: " << &firstnum << endl;
    cout << "Address of secnum: " << &secnum << endl;
    cout << "Address of sum: " << &sum << endl;

    system("pause");
    return 0;
}