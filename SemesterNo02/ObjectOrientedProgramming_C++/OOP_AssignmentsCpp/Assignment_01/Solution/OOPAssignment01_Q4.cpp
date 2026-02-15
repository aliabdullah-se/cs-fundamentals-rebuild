#include <iostream>
#include <string>
using namespace std;

int g_rowCount = 0;
int *g_colSizes = NULL;

string **CreateDynamicArray(char *ws)
{
    int hashCount = 0;

    for (int i = 0; *(ws + i) != '\0'; i++)
    {
        if (*(ws + i) == '#')
        {
            hashCount++;
        }
    }

    // A row can exist before the first separator. For example, two hash
    // marks partition the input into three fields, including any empty ones.
    g_rowCount = hashCount + 1;

    string **dictionary = new string *[g_rowCount];

    g_colSizes = new int[g_rowCount];

    int length = 0;
    while (*(ws + length) != '\0')
    {
        length++;
    }

    int row = 0;
    int start = 0;

    for (int i = 0; i <= length; i++)
    {

        // Treat the string terminator like a separator so the final group is processed without
        // a trailing hash mark.
        if (*(ws + i) == '#' || *(ws + i) == '\0')
        {

            int spaceCount = 0;
            for (int k = start; k < i; k++)
            {
                if (*(ws + k) == ' ')
                {
                    spaceCount++;
                }
            }
            // Each literal space ends one field, so consecutive spaces leave empty strings in
            // the row.
            int cols = spaceCount + 1;

            *(dictionary + row) = new string[cols];

            // Store a width per row because a pointer to the first string carries no array
            // length.
            *(g_colSizes + row) = cols;

            string currentWord = "";
            int colIndex = 0;

            for (int k = start; k < i; k++)
            {
                if (*(ws + k) == ' ')
                {

                    *(*(dictionary + row) + colIndex) = currentWord;

                    currentWord = "";
                    colIndex++;
                }
                else
                {

                    currentWord += *(ws + k);
                }
            }

            // The inner loop stops before the row delimiter. Flush the pending word even when
            // there was no space after it.
            *(*(dictionary + row) + colIndex) = currentWord;

            row++;
            // Skip the hash itself so the next search key starts with the first character of
            // the new row.
            start = i + 1;
        }
    }

    return dictionary;
}

int main()
{

    char input[] = "abandon discontinue vacate#absent missing unavailable#cable wire#calculate compute determine measure#safety security refuge";
    string **thesaurus = CreateDynamicArray(input);

    char choice;

    do
    {
        string searchWord;
        cout << "\nEnter word to paraphrase: ";
        cin >> searchWord;

        bool found = false;

        // Search the dictionary
        for (int i = 0; i < g_rowCount; i++)
        {
            // Only the first field serves as a lookup key. A match elsewhere in the row does
            // not select this entry.
            if (*(*(thesaurus + i) + 0) == searchWord)
            {
                // In a one-word row the final field and the search key both occupy column
                // zero.
                int lastIndex = *(g_colSizes + i) - 1;
                cout << "Replaced word: " << *(*(thesaurus + i) + lastIndex) << endl;
                found = true;
                break;
            }
        }

        if (!found)
        {
            cout << "Word not found in thesaurus." << endl;
        }

        cout << "\nDo you want to search again? (Y/N): ";
        cin >> choice;

    } while (choice == 'Y' || choice == 'y');

    // Release the individual word arrays while the outer table still holds their addresses.
    for (int i = 0; i < g_rowCount; i++)
    {
        delete[] *(thesaurus + i);
    }
    delete[] thesaurus;
    delete[] g_colSizes;

    thesaurus = NULL;
    g_colSizes = NULL;

    cout << "Exiting program. Goodbye!" << endl;

    return 0; 
}