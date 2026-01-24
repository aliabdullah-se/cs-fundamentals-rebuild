#include <iostream>
using namespace std;

constexpr int MAX = 500;

int getLen(const char text[])
{
    int length = 0;
    while (text[length] != '\0')
        ++length;
    return length;
}

void searchPattern(const char text[], const char pattern[])
{
    const int textLength = getLen(text);
    const int patternLength = getLen(pattern);
    bool found = false;

    // Try each valid start, so a previous match can overlap the next one.
    for (int start = 0; start <= textLength - patternLength; ++start)
    {
        int matched = 0;
        // The outer bound leaves room for the entire pattern. Checking matched
        // first also stops the comparison before reading its terminator.
        while (matched < patternLength && text[start + matched] == pattern[matched])
            ++matched;
        if (matched == patternLength)
        {
            cout << "Match at index " << start << '\n';
            found = true;
        }
    }

    if (!found)
        cout << "Pattern not found.\n";
}

int main()
{
    char text[MAX];
    char pattern[MAX];

    cout << "Enter the text: ";
    if (!cin.getline(text, MAX))
    {
        cerr << "Enter a text line of at most " << MAX - 1 << " characters.\n";
        return 1;
    }

    cout << "Enter the pattern: ";
    // A zero-length pattern would match at every boundary, including the end of the text.
    // Require at least one character.
    if (!cin.getline(pattern, MAX) || pattern[0] == '\0')
    {
        cerr << "Enter a nonempty pattern of at most " << MAX - 1 << " characters.\n";
        return 1;
    }

    searchPattern(text, pattern);
}
