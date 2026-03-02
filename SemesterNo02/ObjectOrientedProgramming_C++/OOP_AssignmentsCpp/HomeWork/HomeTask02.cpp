#include <iostream>
#include <stdexcept>
#include <utility>
using namespace std;

class myArray
{
    int size;
    int *ptr;

public:
    myArray()
    {
        size = 0;
        ptr = nullptr;
    }

    explicit myArray(int size)
    {
        if (size < 0)
            throw invalid_argument("Array size cannot be negative");
        this->size = size;
        // The empty initializer sets every integer to zero, including elements the caller
        // never assigns.
        ptr = new int[size]{};
    }

    myArray(const int *arr, int size)
    {
        // A null source is valid for an empty range because the loop never
        // reads an element. Any positive size requires a readable source.
        if (size < 0 || (size > 0 && arr == nullptr))
            throw invalid_argument("Array copy requires a valid size and source");
        this->size = size;
        ptr = new int[size];
        for (int i = 0; i < size; i++)
        {
            *(ptr + i) = *(arr + i);
        }
    }

    myArray(const myArray &obj)
    {
        // Each copy owns its own buffer so writes through one subscript cannot affect the
        // other array.
        size = obj.size;
        ptr = new int[size];
        for (int i = 0; i < size; i++)
        {
            *(ptr + i) = *(obj.ptr + i);
        }
    }

    myArray &operator=(const myArray &obj)
    {
        if (this == &obj)
        {
            return *this;
        }
        // Build the replacement before swapping. The temporary then owns the previous buffer
        // and releases it on return.
        myArray copy(obj);
        swap(size, copy.size);
        swap(ptr, copy.ptr);
        return *this;
    }

    int &operator[](const int i)
    {
        // Check the lower bound explicitly because the subscript accepts signed indices.
        if (i < 0 || i >= size)
            throw out_of_range("Array index is outside the valid range");
        return ptr[i];
    }

    const int &operator[](const int i) const
    {
        if (i < 0 || i >= size)
            throw out_of_range("Array index is outside the valid range");
        // This reference aliases the stored element and remains usable only while its buffer
        // is alive.
        return ptr[i];
    }

    myArray &operator++()
    {
        for (int i = 0; i < size; i++)
        {
            ptr[i]++;
        }
        return *this;
    }

    myArray operator++(int)
    {
        // The deep copy preserves the old element values for callers that use the result of
        // postfix increment.
        myArray temp = *this;

        for (int i = 0; i < size; i++)
        {
            ptr[i]++;
        }
        return temp;
    }

    myArray &operator+=(const myArray &obj)
    {
        // Mismatched lengths leave the entire left operand unchanged, including any prefix
        // shared by both arrays.
        if (size == obj.size)
        {
            for (int i = 0; i < size; i++)
            {
                ptr[i] += obj.ptr[i];
            }
        }
        return *this;
    }

    myArray operator+(const myArray &obj) const
    {
        // Apply the in-place operation to a copy so addition inherits the length policy and
        // preserves both inputs.
        myArray temp = *this;
        temp += obj;
        return temp;
    }

    bool operator==(const myArray &obj) const
    {
        // Comparing lengths first makes the left bound safe for both buffers and distinguishes
        // a matching prefix from equality.
        if (size != obj.size)
            return false;
        for (int i = 0; i < size; i++)
        {
            if (ptr[i] != obj.ptr[i])
                return false;
        }
        return true;
    }

    ~myArray()
    {

        if (ptr != nullptr)
        {
            delete[] ptr;
            ptr = nullptr;
        }
    }
};

int main()
{
    // 1. Constructor call (3 size ka array banaya)
    myArray arr1(3);

    // 2. Subscript Operator [] call (Values daal rahe hain)
    arr1[0] = 10;
    arr1[1] = 20;
    arr1[2] = 30;

    // 3. Copy Constructor call (arr1 ko dekh kar arr2 banaya)
    myArray arr2 = arr1;

    // 4. Addition (+) aur Assignment (=) operator call
    myArray arr3(3);
    arr3 = arr1 + arr2;

    // 5. Increment (++) operator call
    arr1++;

    cout << "OOP Homework Done..." << endl;

    return 0;
}
