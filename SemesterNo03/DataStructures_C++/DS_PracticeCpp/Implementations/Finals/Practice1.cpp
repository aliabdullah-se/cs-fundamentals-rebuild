#include <iostream>
#include <string>
using namespace std;

bool isPalindrome(string str, int left, int right);

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    do
    {
        string str;

        cout << "Enter a string: " << endl;
        getline(cin, str);

        Calculate indices AFTER taking input int left = 0;
        int right = static_cast<int>(str.length()) - 1;

        bool checkPalindrome = isPalindrome(str, left, right);

        if (!checkPalindrome)
        {
            cout << "The string is not a palindrome" << endl;
        }
        else
        {
            cout << "The string is a palindrome" << endl;
        }

    } while (cin);

    system("pause");

    return 0;
}

bool isPalindrome(string str, int left, int right)
{
    if (left >= right)
        return true;

    if (str[left] != str[right])
        return false;

    return isPalindrome(str, left + 1, right - 1);
}

#include <iostream>
#include <string>
using namespace std;

bool isPalindrome(string str, int left, int right);

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    do
    {
        cout << "Enter a string (empty line to quit): " << endl;

        Stop if input fails or the line is empty if (!getline(cin, str) || str.empty()) break;

        int right = static_cast<int>(str.length()) - 1;

        bool checkPalindrome = isPalindrome(str, left, right);

        if (!checkPalindrome)
        {
            cout << "The string is not a palindrome" << endl;
        }
        else
        {
            cout << "The string is a palindrome" << endl;
        }

    } while (cin);

    system("pause");

    return 0;
}

bool isPalindrome(string str, int left, int right)
{
    if (left >= right)
        return true;

    if (str[left] != str[right])
        return false;

    return isPalindrome(str, left + 1, right - 1);
}

#include <iostream>
#include <utility>
using namespace std;

void reverseArray(char arr[], int left, int right)
{
    Base case
    if (left >= right)
    return;

    Swap characters
    swap(arr[left] , arr[right]);
    
    Recursive call
    reverseArray(arr, left + 1 , right-1);
}

int main()
{
    char arr[] = "HELLO";

    reverseArray(arr, 0, 4);

    cout << arr;

    return 0;
}

#include <iostream>
#include <string>
using namespace std;

void hanoi(int n, char from, char to, char aux)
{
    if (n == 0)
        return;

    // Step 1: Move n-1 disks from source to auxiliary
    hanoi(n-1, from , aux , to);

    // Step 2: Move the largest disk
    cout << "Move disk " << n
         << " from " << from
         << " to " << to << endl;

    // Step 3: Move n-1 disks from auxiliary to destination
    hanoi(n-1, aux , to , from);
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    hanoi(3, 'A', 'C', 'B');
    return 0;
}

        // Dynamic Programming with backtracking : Generation of Subsets:

#include <iostream>
#include <cstring>
#include <string>
#include <stility>

using namespace std;

const int size = INT_MAX;

generateSubsets()
{

}

void clearMemory(int *arr[])
{
    delete[] arr;
}
int main()
{
    //Declaring a dynamic Array;
    int size = 0;
    cout<<"Enter the size of the dynamic array"<<" "<<endl;
    
    //Input Validation:
    while(true)
    { 
        if(size < 0 || cin.fail())
        {
          cin.clear();
          cin.ignore(numeric_limits<streamsize>::max(),'\n');
          cout << "Invalid input. Enter a non-negative number: ";
          cin >> size; 
        }
        else
        {
            break;
        }
    }
    
    int arr* = new int [size];


    return 0;
}