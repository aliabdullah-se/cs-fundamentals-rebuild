#include <iostream>
using namespace std;

int main()
{
    int *owner = new int(100);
    int *observer = owner;
    cout << "Observed value: " << *observer << '\n';

    // Delete the shared address once. Neither pointer can be used to read it afterwards.
    delete owner;
    owner = observer = nullptr;

    int *replacement = new int(200);
    cout << "Original value: " << *replacement << '\n';
    delete replacement;
    replacement = nullptr;
    replacement = new int(300);
    cout << "Replacement value: " << *replacement << '\n';
    delete replacement;
}
