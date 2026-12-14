#include <cmath>
#include <iostream>
using namespace std;

int main()
{
    constexpr double pi = 3.14159;
    double price, radius;
    cout << "Enter the pizza price in USD and then the radius in inches: ";
    if (!(cin >> price >> radius) || !isfinite(price) || !isfinite(radius) ||
        price < 0 || radius <= 0)
    {
        cerr << "Enter a nonnegative price and a positive radius.\n";
        return 1;
    }

    const double area = pi * radius * radius;
    if (!isfinite(area) || area == 0 || !isfinite(price / area))
    {
        cerr << "The radius or price is outside the calculation range.\n";
        return 1;
    }
    cout << "Price per square inch: $" << price / area << '\n';
}
