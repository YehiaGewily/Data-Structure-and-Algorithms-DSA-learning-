/**
 * @file main.cpp
 * @author Yehya
 * @brief Binary Search Algorithm implementation.
 * @date 2025-12-05
 * 
 * This program implements the Binary Search algorithm to find an element in a sorted array.
 * Time Complexity: O(log n)
 * Space Complexity: O(1)
 */

#include <iostream>

using namespace std;

/**
 * @brief Performs binary search on a sorted array.
 * 
 * @param arr The sorted array.
 * @param n The size of the array.
 * @param key The element to search for.
 * @return int The index of the element if found, otherwise -1.
 */
int binarySearch(int arr[], int n, int key) {
    int low = 0;
    int high = n - 1;

    while(low <= high) {
        int mid = low + (high - low) / 2; // Avoids overflow for large low and high

        if(arr[mid] == key) {
            return mid;
        }
        else if(arr[mid] < key) {
            low = mid + 1;
        }
        else {
            high = mid - 1;
        }
    }
    return -1; // Element not found
}

int main() {
    cout << "--- Binary Search Algorithm by Yehya ---" << endl;

    int arr[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    int n = sizeof(arr)/sizeof(arr[0]);

    cout << "Array: ";
    for(int i=0; i<n; i++) cout << arr[i] << " ";
    cout << endl;

    int key = 7;
    cout << "Searching for: " << key << endl;
    
    int index = binarySearch(arr, n, key);

    if(index >= 0) {
        cout << "Element " << key << " found at index " << index << endl;
    } else {
        cout << "Element " << key << " not found" << endl;
    }

    return 0;
}
