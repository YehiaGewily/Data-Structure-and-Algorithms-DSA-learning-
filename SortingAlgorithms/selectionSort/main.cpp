/**
 * @file main.cpp
 * @author Yehya
 * @brief Selection Sort Algorithm implementation.
 * @date 2025-12-05
 * 
 * This program implements the Selection Sort algorithm.
 * Time Complexity: O(n^2)
 * Space Complexity: O(1)
 */

#include <iostream>

using namespace std;

/**
 * @brief Swaps two integer values.
 * 
 * @param num1 Pointer to first number.
 * @param num2 Pointer to second number.
 */
void swapFunction(int *num1, int *num2) {
    int temp = *num1;
    *num1 = *num2;
    *num2 = temp;
}

/**
 * @brief Performs Selection Sort on an array.
 * 
 * @param arr The array to sort.
 * @param n The size of the array.
 */
void selectionSort(int arr[], int n) {
    for(int i = 0; i < n - 1; i++) {
        int min_index = i;
        // Find the minimum element in unsorted array
        for(int j = i + 1; j < n; j++) {
            if(arr[j] < arr[min_index]) {
                min_index = j;
            }
        }
        // Swap the found minimum element with the first element
        swapFunction(&arr[min_index], &arr[i]);
    }
}

int main() {
    cout << "--- Selection Sort Algorithm by Yehya ---" << endl;

    int arr[] = {10, 9, 8, 7, 6, 5, 4, 3, 2, 1};
    int n = sizeof(arr)/sizeof(arr[0]);

    cout << "Original Array: ";
    for(int i=0; i<n; i++) cout << arr[i] << " ";
    cout << endl;

    selectionSort(arr, n);
    
    cout << "Sorted Array:   ";
    for(int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;

    return 0;
}
