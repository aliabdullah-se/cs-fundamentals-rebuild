#include <iostream>
using namespace std;

int main()
{
    const char *names[] = {"Espresso", "Latte", "Cappuccino"};
    const int prices[] = {230, 150, 250};

    long long userId = 1;
    while (true)
    {
        cout << "\nWelcome to Fast Hub Coffee Shop\n"
             << "1. Espresso - Rs 230\n2. Latte - Rs 150\n3. Cappuccino - Rs 250\n"
             << "Enter your choice (1-3) or 0 to exit: ";

        int choice;
        if (!(cin >> choice))
            return cin.eof() ? 0 : 1;
        if (choice == 0)
        {
            cout << "Thank you for visiting Fast Hub Coffee Shop!\n";
            return 0;
        }
        // Handle zero as the exit command first. Only choices 1 through 3 may be converted to
        // array indices.
        if (choice < 1 || choice > 3)
        {
            cout << "Invalid choice. Please select a valid option.\n";
            continue;
        }

        int quantity;
        cout << "Enter the number of cups: ";
        if (!(cin >> quantity) || quantity <= 0)
        {
            cerr << "Enter a positive number of cups.\n";
            return 1;
        }

        char sugar, cream;
        cout << "Need added sugar? (Y/N): ";
        if (!(cin >> sugar) || (sugar != 'Y' && sugar != 'y' && sugar != 'N' && sugar != 'n'))
        {
            cerr << "Answer Y or N for sugar.\n";
            return 1;
        }
        cout << "Need whipped cream? (Y/N): ";
        if (!(cin >> cream) || (cream != 'Y' && cream != 'y' && cream != 'N' && cream != 'n'))
        {
            cerr << "Answer Y or N for whipped cream.\n";
            return 1;
        }

        // The one-based menu maps to a zero-based price array. Add-ons are charged per cup.
        int unitPrice = prices[choice - 1];
        if (sugar == 'Y' || sugar == 'y')
            unitPrice += 30;
        if (cream == 'Y' || cream == 'y')
            unitPrice += 50;
        // The leading 1LL widens the multiplication before it runs. Assigning
        // an int product to a long long afterward would be too late for large orders.
        const long long price = 1LL * unitPrice * quantity;
        // All prices are multiples of five rupees, so the 20% tax is exact.
        const long long tax = price / 5;

        cout << "\nSummary Of Your Order\n"
             << "User ID: " << userId++ << '\n'
             << "Coffee Type: " << names[choice - 1] << '\n'
             << "Quantity: " << quantity << '\n'
             << "Price: Rs " << price << '\n'
             << "Service Tax: Rs " << tax << '\n'
             << "Total Amount: Rs " << price + tax << '\n';
    }
}
