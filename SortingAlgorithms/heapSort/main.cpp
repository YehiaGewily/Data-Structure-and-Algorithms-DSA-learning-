/**
 * @file main.cpp
 * @author Yehya
 * @brief Heap Sort Algorithm implementation.
 * @date 2025-12-05
 * 
 * This program implements the Heap Sort algorithm.
 * Time Complexity: O(n log n)
 * Space Complexity: O(1)
 */

#include <iostream>
#include <cstdlib>
#include <algorithm> // For swap

using namespace std;

/**
 * @brief Heapifies a subtree rooted with node i which is an index in arr[].
 * n is size of heap.
 * 
 * @param arr The array to heapify.
 * @param n Size of the heap.
 * @param i Index of the root of the subtree.
 */
void heapify(int arr[], int n, int i)
{
    int largest = i; // Initialize largest as root
    int l = 2*i + 1; // Left child
    int r = 2*i + 2; // Right child

    // If left child is larger than root
    if (l < n && arr[l] > arr[largest])
        largest = l;

    // If right child is larger than largest so far
    if (r < n && arr[r] > arr[largest])
        largest = r;

    // If largest is not root
    if (largest != i)
    {
        swap(arr[i], arr[largest]);

        // Recursively heapify the affected sub-tree
        heapify(arr, n, largest);
    }
}

/**
 * @brief Main function to do heap sort.
 * 
 * @param arr The array to sort.
 * @param n The size of the array.
 */
void heapSort(int arr[], int n) {
    // Build heap (rearrange array)
    for(int i = n/2 - 1; i >= 0; i--) {
        heapify(arr, n, i);
    }

    // One by one extract an element from heap
    for(int i = n - 1; i >= 0; i--) {
        // Move current root to end
        swap(arr[0], arr[i]);

        // call max heapify on the reduced heap
        heapify(arr, i, 0);
    }
}

int main() {
    cout << "--- Heap Sort Algorithm by Yehya ---" << endl;

    int arr[] = {10, 9, 8, 7, 6, 5, 4, 4, 3, 3, 3, 1};
    int n = sizeof(arr)/sizeof(arr[0]);

    cout << "Original Array: ";
    for(int i=0; i<n; i++) cout << arr[i] << " ";
    cout << endl;

    heapSort(arr, n);
    
    cout << "Sorted Array:   ";
    for(int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
    
    return 0;
}
