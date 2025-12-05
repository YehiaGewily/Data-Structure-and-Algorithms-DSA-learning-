/**
 * @file main.cpp
 * @author Yehya
 * @brief Insertion Sort Algorithm implementation.
 * @date 2025-12-05
 * 
 * This program implements the Insertion Sort algorithm.
 * Time Complexity: O(n^2)
 * Space Complexity: O(1)
 */

#include <iostream>

using namespace std;

/**
 * @brief Performs Insertion Sort on an array.
 * 
 * @param arr The array to sort.
 * @param n The size of the array.
 */
void insertionSort(int arr[], int n) {
    for(int i = 1; i < n; i++) {
        int num = arr[i];
        int j = i - 1;

        // Move elements of arr[0..i-1], that are greater than num,
        // to one position ahead of their current position
        while(j >= 0 && arr[j] > num) {
            arr[j + 1] = arr[j];
            j = j - 1;
        }

        arr[j + 1] = num;
    }
}

int main() {
    cout << "--- Insertion Sort Algorithm by Yehya ---" << endl;

    int arr[] = {10, 9, 8, 7, 6, 5, 22, 3, 2, 1};
    int n = sizeof(arr)/sizeof(arr[0]);

    cout << "Original Array: ";
    for(int i=0; i<n; i++) cout << arr[i] << " ";
    cout << endl;

    insertionSort(arr, n);

    cout << "Sorted Array:   ";
    for(int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;

    return 0;
}
