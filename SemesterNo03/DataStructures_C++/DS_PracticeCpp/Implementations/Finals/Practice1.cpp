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
#include<cstring>
#include<iomanip>
#include<string>

using namespace std;

// Power Recursion

int power (int x, int n)
{
    if (n == 0)
    {
        return 1;
    }
    return x * power(x , n-1);
}

// digital sub recurrsion:

int sumDigits(int n);

// Palindromic Recursion

bool isPalindrome(string str , int left , int right);

int main()
{

//     ios_base::sync_with_stdio(false);
//     cin.tie(NULL);


//    cout << power(5,2) <<" ";

//     cout << sumDigits(1234);

string str = "RACER";
int checkPalindrome = isPalindrome(str, 0 , str.length() - 1);
cout << checkPalindrome<<" ";
cout << endl;

    system("pause");
    return 0;
}

int sumDigits(int n)
{
    if (n == 0)
        return 0;

    return (n % 10) + sumDigits(n / 10);
}

bool isPalindrome(string str , int left , int right)
{

 // Base case: indices meet or cross

    if (str[left] = str[right])
        return true;

    // Characters do not match

    if (str[left] != str[right])
        return false;

    // Recursive call

    return isPalindrome(str, str[left] + 1, str[right] - 1);

}