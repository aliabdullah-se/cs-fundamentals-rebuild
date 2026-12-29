// recursive Palinderome Check Redefined by me

#include <iostream>
using namespace std;

// valid Palindrome:

bool isPalinderome(string str, int left, int right);

int main() 
{
 
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    string str;
    int left = 0;
    int right = (str.length() - 1);

    cout<<"Enter a Valid String in the String Function"<<endl;
    getline(cin , str);
    
    // Checking the Palinderome of a String;
    int checkPalinderome = isPalinderome(str, left , right);

    if (checkPalinderome == 0)
    {
        cout<< "The String is Not a Palinderome" << " " << endl;
    }
    else 
    {
        cout<<"The String is a Palinderome"<<endl;
    }

    system ("pause");
    return 0;
}

bool isPalinderome(string str, int left, int right)
{
    // True Case: (Is Palinderome String)

    if (left >= right)
    {
        return true;
    }

    // False Case: (Not is Palinderome String)

    if (str[left] != str[right])
    {
        return false;
    }

    // Recursive Step:
    
    return  isPalinderome(str, (left + 1) , (right - 1));

}