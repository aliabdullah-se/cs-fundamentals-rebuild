

//In While Loop
// #include<iostream>
// using namespace std;

// int main()
// {
//     int i = 1 , num, rang, result;

//     cout<<"======================================================="<<endl;
//     cout<<"This Program prints a multiplication table of a Number"<<endl;
//     cout<<"======================================================="<<endl;

//     cout<<"Enter the number for table"<<endl;

//     cin>>num;

//     cout<<"Enter the Range For the table"<<endl;

//     cin>>rang;

//     while(i <= rang)
//     {
//          result  = num * i;

//          cout<<num << " x " << i << " = " << result << endl;

//          i++;
//     }
// return 0;
// }

//In For Loop
#include <iostream>
using namespace std;

int main()
{
    int num, rang;

    cout << "=======================================================" << endl;
    cout << "This Program prints a multiplication table of a Number" << endl;
    cout << "=======================================================" << endl;

    cout << "Enter the number for table" << endl;

    if (!(cin >> num))
    {
        cerr << "Enter an integer for the table.\n";
        return 1;
    }

    cout << "Enter the Range For the table" << endl;

    if (!(cin >> rang) || rang <= 0)
    {
        cerr << "Enter a positive table length.\n";
        return 1;
    }

    // The long long counter promotes the multiplication itself. A wide destination alone would
    // not protect an int product.
    for (long long i = 1; i <= rang; ++i)
    {
        const long long result = num * i;
        cout << num << " x " << i << " = " << result << '\n';
    }

    return 0;
}