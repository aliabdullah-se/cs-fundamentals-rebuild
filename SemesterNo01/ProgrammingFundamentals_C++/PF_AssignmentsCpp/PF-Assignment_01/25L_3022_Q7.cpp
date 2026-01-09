#include <iostream>
#include <string>
using namespace std;

int main() {
    string input;
    cout << "Enter an 8-digit number: ";
    // Check the original token before conversion. A numeric read would
    // discard leading zeros and could accept a sign as part of the input.
    if (!(cin >> input) || input.size() != 8 || input.front() == '0' ||
        input.find_first_not_of("0123456789") != string::npos) {
        cerr << "Enter a positive eight-digit integer.\n";
        return 1;
    }
    const long long original_number = stoll(input);
    long long number = original_number;
    
    // Extracting each digit using division and modulo
    int digit1 = number % 10;          // Last digit
    number = number / 10;
    
    int digit2 = number % 10;          // 7th digit
    number = number / 10;
    
    int digit3 = number % 10;          // 6th digit
    number = number / 10;
    
    int digit4 = number % 10;          // 5th digit
    number = number / 10;
    
    int digit5 = number % 10;          // 4th digit
    number = number / 10;
    
    int digit6 = number % 10;          // 3rd digit
    number = number / 10;
    
    int digit7 = number % 10;          // 2nd digit
    number = number / 10;
    
    int digit8 = number % 10;          // 1st digit
    
    cout << "\nOriginal number: " << original_number << endl;
    
    // Printing the number in reverse order
    cout << "Number in reverse order: " << digit1 << digit2 << digit3 << digit4 << digit5 << digit6 << digit7 << digit8 << endl;
    
    // Calculating sum of digits
    int sum = digit1 + digit2 + digit3 + digit4 + digit5 + digit6 + digit7 + digit8;
    cout << "Sum of digits: " << sum << endl;
    
    // Checking if palindrome
    // There are only four distinct mirror pairs. The innermost comparison checks the two
    // digits on either side of the midpoint.
    if (digit1 == digit8 && digit2 == digit7 && digit3 == digit6 && digit4 == digit5) {
        cout << "The number IS a palindrome" << endl;
    } else {
        cout << "The number is NOT a palindrome" << endl;
    }
    
    return 0;
}