#include <charconv>
#include <iostream>
#include <stdexcept>
#include <string>
using namespace std;

string compress(const string &text)
{
    string encoded;
    size_t start = 0;
    while (start < text.size())
    {
        size_t end = start + 1;
        // end is exclusive. If the last run reaches the string boundary, end - start still
        // counts every character in it.
        while (end < text.size() && text[end] == text[start])
            ++end;

        // Each run has one literal character, a decimal count, and a semicolon.
        encoded += text[start];
        encoded += to_string(end - start);
        encoded += ';';
        start = end;
    }
    return encoded;
}

string decompress(const string &encoded)
{
    string decoded;
    size_t cursor = 0;
    while (cursor < encoded.size())
    {
        // Consume the literal before scanning the count so a digit can also be the payload.
        const char character = encoded[cursor++];
        const size_t delimiter = encoded.find(';', cursor);
        if (delimiter == string::npos)
            throw invalid_argument("Run count must end with a semicolon");

        size_t count;
        const char *end = encoded.data() + delimiter;
        const auto result = from_chars(encoded.data() + cursor, end, count);
        // from_chars can parse a numeric prefix successfully. Requiring the
        // end pointer to reach the delimiter rejects counts such as 12x.
        if (result.ec != errc{} || result.ptr != end || count == 0)
            throw invalid_argument("Run count must be a positive decimal number");

        decoded.append(count, character);
        cursor = delimiter + 1;
    }
    return decoded;
}

int main()
{
    string text;
    cout << "Enter the text to compress: ";
    if (!getline(cin, text))
    {
        cerr << "Expected a line of text.\n";
        return 1;
    }

    const string encoded = compress(text);
    cout << "Compressed String: " << encoded << '\n';
    cout << "Decompressed String: " << decompress(encoded) << '\n';
}
