// M2. Managing Memory Programming Project.cpp
// Programmer: Sean Greene
// Program: Reverse Array Program
// Date: 3/3/2026
// Requirements:
// Create a C++ program that fills an array of integers and then calls a function named ReverseArray to dynamically create a new array containing the same values in reverse order.
// The program must display both the original and reversed arrays using a print function.
// The ReverseArray function must allocate memory dynamically using new and return a pointer to the reversed array.
// The program must properly free the dynamically allocated memory using delete[] before it ends.

#include <iostream>

using namespace std;

int* ReverseArray(const int arr[], int size);
void print(const int arr[], int size);

int main()
{
    const int size = 5;

    int numbers[size] = { 10, 20, 30, 40, 50 };

    int* reversed = ReverseArray(numbers, size);

    cout << "original array: ";
    print(numbers, size);

    cout << "reversed array: ";
    print(reversed, size);

    delete[] reversed;

    return 0;
}

int* ReverseArray(const int arr[], int size)
{
    int* new_array = new int[size];

    for (int i = 0; i < size; i++)
    {
        new_array[i] = arr[size - 1 - i];
    }

    return new_array;
}

void print(const int arr[], int size)
{
    for (int i = 0; i < size; i++)
    {
        cout << arr[i] << " ";
    }
    cout << endl;
}
