/**
 * @file main.cpp
 * @author Yehya
 * @brief Bubble Sort Algorithm implementation.
 * @date 2025-12-05
 * 
 * This program implements the Bubble Sort algorithm to sort an array.
 * It includes both the standard and optimized versions.
 * Time Complexity: O(n^2)
 * Space Complexity: O(1)
 */

#include <iostream>
#include <cstdlib>

using namespace std;

/**
 * @brief Standard Bubble Sort algorithm.
 * 
 * @param arr The array to sort.
 * @param n The size of the array.
 */
void bubbleSort(int arr[], int n) {
    for(int i = 0; i < n - 1; i++) {
        for(int j = 0; j < n - 1 - i; j++) {
            if(arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

/**
 * @brief Optimized Bubble Sort algorithm.
 * Stops if no swaps occur in a pass, indicating the array is already sorted.
 * 
 * @param arr The array to sort.
 * @param n The size of the array.
 */
void betterBubbleSort(int arr[], int n) {
    bool swapped;
    for(int i = 0; i < n - 1; i++) {
        swapped = false;
        for(int j = 0; j < n - 1 - i; j++) {
            if(arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                swapped = true;
            }
        }
        // If no two elements were swapped by inner loop, then break
        if(swapped == false) {
            break;
        }
    }
}

int main() {
    cout << "--- Bubble Sort Algorithm by Yehya ---" << endl;

    int arr[] = {10, 9, 8, 7, 6, 5, 4, 3, 2, 1};
    int n = sizeof(arr)/sizeof(arr[0]);
    
    cout << "Original Array: ";
    for(int i=0; i<n; i++) cout << arr[i] << " ";
    cout << endl;

    betterBubbleSort(arr, n);
    
    cout << "Sorted Array:   ";
    for(int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
    
    return 0;
}
