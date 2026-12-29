// Recurrsion:

// #include <iostream>
// using namespace std;

// void countdown(int n)
// {
//     if (n == 0)
//     {
//         return ;
//     }
// cout<< n << " ";

//      countdown(n - 1);

// cout<< n << " ";

// }

// int main()
// {

//     countdown(3);
    
//     system("pause");
//     return 0;
// }

// #include <iostream>
// using namespace std;

// int factorial (int n)
// {
//     if (n == 0)
//     {
//         return 1;
//     }

//     return n * factorial (n - 1);
// }

// int main() {
    
//    int factorialnum = factorial(5);

//    cout<< factorialnum;
    
//     return 0;
// }


#include<iostream>
using namespace std;

// Power Recursion

int power (int x, int n)
{
    if (n == 0)
    {
        return 1;
    }
    return x * power(x , n-1)
}

int main()
{


    system("pause");
    return 0;
}
