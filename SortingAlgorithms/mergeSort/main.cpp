/**
 * @file main.cpp
 * @author Yehya
 * @brief Merge Sort Algorithm implementation.
 * @date 2025-12-05
 * 
 * This program implements the Merge Sort algorithm using the Divide and Conquer approach.
 * Time Complexity: O(n log n)
 * Space Complexity: O(n)
 */

#include <iostream>
#include <vector>

using namespace std;

/**
 * @brief Merges two subarrays of arr[].
 * First subarray is arr[low..mid]
 * Second subarray is arr[mid+1..high]
 * 
 * @param arr The array to be sorted.
 * @param low Starting index.
 * @param mid Middle index.
 * @param high Ending index.
 */
void mergeArray(int arr[], int low, int mid, int high) {
    int size1 = mid - low + 1;
    int size2 = high - mid;

    // Create temp arrays
    vector<int> leftArr(size1);
    vector<int> rightArr(size2);

    // Copy data to temp arrays
    for(int i = 0; i < size1; i++) {
        leftArr[i] = arr[low + i];
    }
    for(int j = 0; j < size2; j++) {
        rightArr[j] = arr[mid + 1 + j];
    }

    int i = 0; // Initial index of first subarray
    int j = 0; // Initial index of second subarray
    int k = low; // Initial index of merged subarray

    while(i < size1 && j < size2) {
        if(leftArr[i] <= rightArr[j]) {
            arr[k] = leftArr[i];
            i++;
        }
        else {
            arr[k] = rightArr[j];
            j++;
        }
        k++;
    }

    // Copy the remaining elements of leftArr[], if any
    while(i < size1) {
        arr[k] = leftArr[i];
        i++;
        k++;
    }

    // Copy the remaining elements of rightArr[], if any
    while(j < size2) {
        arr[k] = rightArr[j];
        j++;
        k++;
    }
}

/**
 * @brief Main function that sorts arr[low..high] using Merge()
 * 
 * @param arr The array to be sorted.
 * @param low Starting index.
 * @param high Ending index.
 */
void mergeSort(int arr[], int low, int high) {
    if(low < high) {
        int mid = low + (high - low) / 2;

        // Sort first and second halves
        mergeSort(arr, low, mid);
        mergeSort(arr, mid + 1, high);

        mergeArray(arr, low, mid, high);
    }
}

int main() {
    cout << "--- Merge Sort Algorithm by Yehya ---" << endl;

    int arr[] = {10, 9, 8, 7, 6, 5, 5, 4, 4, 3, 3, 2, 1, 1};
    int n = sizeof(arr)/sizeof(arr[0]);

    cout << "Original Array: ";
    for(int i=0; i<n; i++) cout << arr[i] << " ";
    cout << endl;

    mergeSort(arr, 0, n - 1); // Corrected range to n-1

    cout << "Sorted Array:   ";
    for(int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;

    return 0;
}
