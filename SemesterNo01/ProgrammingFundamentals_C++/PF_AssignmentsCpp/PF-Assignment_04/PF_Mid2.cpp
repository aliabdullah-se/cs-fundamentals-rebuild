#include <iostream>
using namespace std;

void printConvolution(const int input[], int sizeInput, const int filter[], int sizeFilter)
{
    if (sizeFilter <= 0 || sizeFilter > sizeInput)
    {
        cerr << "The filter must fit inside the input.\n";
        return;
    }

    cout << "Output:";
    // Emit each complete window that fits. This gives sizeInput - sizeFilter + 1 outputs with no padding.
    for (int start = 0; start <= sizeInput - sizeFilter; ++start)
    {
        long long sum = 0;
        for (int offset = 0; offset < sizeFilter; ++offset)
        {
            // The input walks forward while the filter walks backward. For a three-tap filter,
            // offsets 0, 1, 2 use taps 2, 1, 0.
            sum += static_cast<long long>(input[start + offset]) * filter[sizeFilter - 1 - offset];
        }
        cout << ' ' << sum;
    }
    cout << '\n';
}

int main()
{
    const int input[] = {1, 2, 3, 4, 5};
    const int filter[] = {1, 0, -1};
    printConvolution(input, 5, filter, 3);
}
