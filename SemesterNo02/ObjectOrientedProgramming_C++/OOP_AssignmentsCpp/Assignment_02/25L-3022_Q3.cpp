#include <iostream>
#include <limits>
#include <stdexcept>
using namespace std;

class CalendarDate
{
private:
    int day, month, year;

    bool isLeapYear(int y) const
    {
        // The century exception distinguishes 1900 from 2000 even though both years are
        // divisible by four.
        return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
    }

    int daysInMonth(int m, int y) const
    {
        if (m == 2)
            return isLeapYear(y) ? 29 : 28;
        if (m == 4 || m == 6 || m == 9 || m == 11)
            return 30;
        return 31;
    }

    bool isValid(int d, int m, int y) const
    {
        // Check the month range before asking for a length because daysInMonth defaults to 31
        // for unrecognized months.
        if (y < 1 || m < 1 || m > 12)
            return false;
        if (d < 1 || d > daysInMonth(m, y))
            return false;
        return true;
    }

    static long long daysBeforeYear(long long yearNumber)
    {
        const long long completedYears = yearNumber - 1;
        // Count every fourth year, subtract the centuries, then restore the
        // multiples of 400. Only years before the requested year belong here.
        return 365 * completedYears + completedYears / 4 - completedYears / 100 +
               completedYears / 400;
    }

    // Use 01-01-0001 as the zero-based ordinal for all calendar arithmetic.
    long long toTotalDays() const
    {
        long long total = daysBeforeYear(year) + day - 1;
        // Count only complete months. The partial month is already included in the initial day
        // offset.
        for (int m = 1; m < month; ++m)
            total += daysInMonth(m, year);
        return total;
    }

    void fromTotalDays(long long totalDays)
    {
        long long first = 1;
        // Widen before adding one so the exclusive upper year can exceed the largest
        // representable int.
        long long last = 1LL + numeric_limits<int>::max();
        // Reject out-of-range shifts before changing the date fields so a failed subtraction
        // leaves the date intact.
        if (totalDays < 0 || totalDays >= daysBeforeYear(last))
            throw out_of_range("Date is outside the supported year range");

        // The target lies on or after the start of first and before the start of last.
        // Adjacent bounds identify the year.
        while (first + 1 < last)
        {
            const long long middle = first + (last - first) / 2;
            if (daysBeforeYear(middle) <= totalDays)
                first = middle;
            else
                last = middle;
        }

        year = static_cast<int>(first);
        totalDays -= daysBeforeYear(year);
        month = 1;
        // Equality means the first day of the following month because the remaining offset
        // starts at zero.
        while (totalDays >= daysInMonth(month, year))
        {
            totalDays -= daysInMonth(month, year);
            ++month;
        }
        // The remainder counts completed days within the month. Calendar day numbers start at
        // one.
        day = static_cast<int>(totalDays) + 1;
    }

public:
    CalendarDate()
    {
        day = 1;
        month = 1;
        year = 2000;
    }

    CalendarDate(int d, int m, int y)
    {
        if (isValid(d, m, y))
        {
            day = d;
            month = m;
            year = y;
        }
        else
        {
            cout << "Invalid Date! Reset to: 01-01-2000" << endl;
            // Invalid triples reset all three fields to the default date, even when only the
            // day was invalid.
            day = 1;
            month = 1;
            year = 2000;
        }
    }

    // Keep this constructor's public offset relative to 01-01-2000.
    CalendarDate(int totalDays)
    {
        fromTotalDays(daysBeforeYear(2000) + totalDays);
    }

    CalendarDate(const CalendarDate &other)
    {
        day = other.day;
        month = other.month;
        year = other.year;
    }

    bool isLeapYear() const
    {
        return isLeapYear(year);
    }

    bool isValid() const
    {
        return isValid(day, month, year);
    }

    void addDays(int n)
    {
        // Shifting the serial day count lets the inverse conversion handle month boundaries
        // and leap days together.
        fromTotalDays(toTotalDays() + n);
    }

    void subtractDays(int n)
    {
        fromTotalDays(toTotalDays() - n);
    }

    void print(int fmt) const
    {
        if (fmt == 1)
        {
            cout << (day < 10 ? "0" : "") << day << "-" << (month < 10 ? "0" : "") << month
                 << "-" << year << endl;
        }
        else if (fmt == 2)
        {
            // An empty entry at index zero lets the stored month number select its name
            // directly.
            const char *months[] = {"",        "January",  "February", "March",  "April",
                                    "May",     "June",     "July",     "August", "September",
                                    "October", "November", "December"};
            cout << months[month] << " " << day << ", " << year << endl;
        }
        else if (fmt == 3)
        {
            cout << year << "/" << (month < 10 ? "0" : "") << month << "/"
                 << (day < 10 ? "0" : "") << day << endl;
        }
    }

    // Arithmetic
    CalendarDate operator+(int n) const
    {
        CalendarDate result(*this);
        result.addDays(n);
        return result;
    }

    friend CalendarDate operator+(int n, const CalendarDate &d)
    {
        // Forward integer-first addition to the member overload so both operand orders share
        // the same range checks.
        return d + n;
    }

    CalendarDate operator-(int n) const
    {
        CalendarDate result(*this);
        result.subtractDays(n);
        return result;
    }

    long long operator-(const CalendarDate &other) const
    {
        // The difference is signed. Equal dates are zero days apart and an earlier left
        // operand gives a negative result.
        return toTotalDays() - other.toTotalDays();
    }

    // Compound
    CalendarDate &operator+=(int n)
    {
        addDays(n);
        return *this;
    }

    CalendarDate &operator-=(int n)
    {
        subtractDays(n);
        return *this;
    }

    // Increment/Decrement
    CalendarDate &operator++()
    {
        addDays(1);
        return *this;
    }

    CalendarDate operator++(int)
    {
        CalendarDate temp(*this);
        addDays(1);
        return temp;
    }

    CalendarDate &operator--()
    {
        subtractDays(1);
        return *this;
    }

    CalendarDate operator--(int)
    {
        CalendarDate temp(*this);
        subtractDays(1);
        return temp;
    }

    // Comparison
    bool operator==(const CalendarDate &o) const
    {
        return toTotalDays() == o.toTotalDays();
    }

    bool operator!=(const CalendarDate &o) const
    {
        return toTotalDays() != o.toTotalDays();
    }

    bool operator<(const CalendarDate &o) const
    {
        return toTotalDays() < o.toTotalDays();
    }

    bool operator>(const CalendarDate &o) const
    {
        return toTotalDays() > o.toTotalDays();
    }

    bool operator<=(const CalendarDate &o) const
    {
        return toTotalDays() <= o.toTotalDays();
    }

    bool operator>=(const CalendarDate &o) const
    {
        return toTotalDays() >= o.toTotalDays();
    }

    void operator()() const
    {
        print(1);
        print(2);
        print(3);
    }

    friend ostream &operator<<(ostream &os, const CalendarDate &d)
    {
        os << (d.day < 10 ? "0" : "") << d.day << "-" << (d.month < 10 ? "0" : "") << d.month
           << "-" << d.year;
        return os;
    }

    friend istream &operator>>(istream &is, CalendarDate &d)
    {
        int dd, mm, yy;
        if (!(is >> dd >> mm >> yy))
            return is;
        if (d.isValid(dd, mm, yy))
        {
            d.day = dd;
            d.month = mm;
            d.year = yy;
        }
        else
        {
            cout << "Invalid Date! Reset to: 01-01-2000" << endl;
            d.day = 1;
            d.month = 1;
            d.year = 2000;
        }
        return is;
    }
};

int main()
{
    int choice;
    CalendarDate d1, d2;
    do
    {
        cout << endl;
        cout << "============================================" << endl;
        cout << "         Calendar Management System         " << endl;
        cout << "============================================" << endl;
        cout << "1.  Enter a new date" << endl;
        cout << "2.  Display date" << endl;
        cout << "3.  Add days" << endl;
        cout << "4.  Subtract days" << endl;
        cout << "5.  Compare two dates" << endl;
        cout << "6.  Find difference between two dates" << endl;
        cout << "7.  Test increment operators (++ prefix & postfix)" << endl;
        cout << "8.  Test decrement operators (-- prefix & postfix)" << endl;
        cout << "9.  Test compound operators += and -=" << endl;
        cout << "10. Check leap year" << endl;
        cout << "11. Display in all formats (function call operator)" << endl;
        cout << "12. Exit" << endl;
        cout << "--------------------------------------------" << endl;
        cout << "Enter your choice: ";

        cin >> choice;

        if (cin.fail())
        {
            if (cin.eof())
                return 0;
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid Input! Please enter a valid number." << endl;
            continue;
        }

        try
        {
            switch (choice)
            {
                case 1:
                    cout << "Enter date (DD MM YYYY): ";
                    cin >> d1;
                    break;
                case 2:
                    cout << "Date is: " << d1 << endl;
                    break;
                case 3:
                    int addD;
                    cout << "Add days: ";
                    if (!(cin >> addD))
                        break;
                    d1 += addD;
                    cout << "New Date: " << d1 << endl;
                    break;
                case 4:
                    int subD;
                    cout << "Subtract days: ";
                    if (!(cin >> subD))
                        break;
                    d1 -= subD;
                    cout << "New Date: " << d1 << endl;
                    break;
                case 5:
                    cout << "Enter second date (DD MM YYYY): ";
                    if (!(cin >> d2))
                        break;
                    cout << "Equal? " << (d1 == d2 ? "Yes" : "No") << endl;
                    cout << "First < Second? " << (d1 < d2 ? "Yes" : "No") << endl;
                    cout << "First > Second? " << (d1 > d2 ? "Yes" : "No") << endl;
                    break;
                case 6:
                    cout << "Enter second date (DD MM YYYY): ";
                    if (!(cin >> d2))
                        break;
                    cout << "Difference: " << (d1 - d2) << " days" << endl;
                    break;
                case 7:
                    cout << "Original: " << d1 << endl;
                    cout << "Prefix (++d1): " << ++d1 << endl;
                    cout << "Postfix (d1++): " << d1++ << " (now " << d1 << ")" << endl;
                    break;
                case 8:
                    cout << "Original: " << d1 << endl;
                    cout << "Prefix (--d1): " << --d1 << endl;
                    cout << "Postfix (d1--): " << d1-- << " (now " << d1 << ")" << endl;
                    break;
                case 9:
                    int cDays;
                    cout << "Add using += : ";
                    if (!(cin >> cDays))
                        break;
                    d1 += cDays;
                    cout << "New Date: " << d1 << endl;
                    break;
                case 10:
                    cout << "Leap year? " << (d1.isLeapYear() ? "Yes" : "No") << endl;
                    break;
                case 11:
                    d1();
                    break;
                case 12:
                    cout << "Exiting Calendar System. !!!" << endl;
                    break;
                default:
                    cout << "Invalid choice! Enter between 1 and 12." << endl;
            }
        }
        catch (const out_of_range &error)
        {
            cerr << error.what() << '\n';
        }
    } while (choice != 12);

    return 0;
}