// #include <iostream>
// #include <string>
// using namespace std;

// bool isPalindrome(string str, int left, int right);

// int main()
// {
//     ios_base::sync_with_stdio(false);
//     cin.tie(NULL);
//     do
//     {
//         string str;

//         cout << "Enter a string: " << endl;
//         getline(cin, str);

//         Calculate indices AFTER taking input
//         int left = 0;
//         int right = static_cast<int>(str.length()) - 1;

//         bool checkPalindrome = isPalindrome(str, left, right);

//         if (!checkPalindrome)
//         {
//             cout << "The string is not a palindrome" << endl;
//         }
//         else
//         {
//             cout << "The string is a palindrome" << endl;
//         }

//     } while (cin);

//     system("pause");
    
//     return 0;
// }

// bool isPalindrome(string str, int left, int right)
// {
//     if (left >= right)
//         return true;

//     if (str[left] != str[right])
//         return false;

//     return isPalindrome(str, left + 1, right - 1);
// }




// #include <iostream>
// #include <string>
// using namespace std;

// bool isPalindrome(string str, int left, int right);

// int main()
// {
//     ios_base::sync_with_stdio(false);
//     cin.tie(NULL);
//     do
//     {
//         cout << "Enter a string (empty line to quit): " << endl;

//         Stop if input fails or the line is empty
//         if (!getline(cin, str) || str.empty())
//             break;

//         int right = static_cast<int>(str.length()) - 1;

//         bool checkPalindrome = isPalindrome(str, left, right);

//         if (!checkPalindrome)
//         {
//             cout << "The string is not a palindrome" << endl;
//         }
//         else
//         {
//             cout << "The string is a palindrome" << endl;
//         }

//     } while (cin);

//     system("pause");
    
//     return 0;
// }

// bool isPalindrome(string str, int left, int right)
// {
//     if (left >= right)
//         return true;

//     if (str[left] != str[right])
//         return false;

//     return isPalindrome(str, left + 1, right - 1);
// }


// #include <iostream>
// #include <utility>
// using namespace std;

// void reverseArray(char arr[], int left, int right)
// {
//     Base case
//     if (left >= right)
//     return;

//     Swap characters
//     swap(arr[left] , arr[right]);
    
//     Recursive call
//     reverseArray(arr, left + 1 , right-1);
// }

// int main()
// {
//     char arr[] = "HELLO";

//     reverseArray(arr, 0, 4);

//     cout << arr;

//     return 0;
// }


// Tower of Hanoi : Recurrsion problem

// #include <iostream>
// using namespace std;



// int main() {
    
//     return 0;
// }