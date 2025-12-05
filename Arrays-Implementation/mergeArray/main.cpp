/**
 * @file main.cpp
 * @author Yehya
 * @brief Implementation of merging two sorted arrays.
 * @date 2025-12-05
 * 
 * This program merges two sorted arrays into a single sorted array.
 * Time Complexity: O(n1 + n2)
 * Space Complexity: O(n1 + n2)
 */

#include <iostream>
#include <vector>

using namespace std;

/**
 * @brief Merges two sorted arrays.
 * 
 * @param arr1 First sorted array.
 * @param arr2 Second sorted array.
 * @param size1 Size of the first array.
 * @param size2 Size of the second array.
 * @return int* Pointer to the newly created merged array.
 */
int *mergeArray(int *arr1, int *arr2, int size1, int size2) {
    if(size1 == 0) return arr1;
    if(size2 == 0) return arr2;

    int *arr = new int[size1 + size2];
    int index1 = 0, index2 = 0, index = 0;

    // Traverse both arrays
    while(index1 < size1 && index2 < size2) {
        if(arr1[index1] <= arr2[index2]) {
            arr[index++] = arr1[index1++];
        } else {
            arr[index++] = arr2[index2++];
        }
    }

    // Copy remaining elements of arr1, if any
    while(index1 < size1) {
        arr[index++] = arr1[index1++];
    }

    // Copy remaining elements of arr2, if any
    while(index2 < size2) {
        arr[index++] = arr2[index2++];
    }

    return arr;
}

int main() {
    cout << "--- Merge Sorted Arrays by Yehya ---" << endl;

    int arr1[] = {1, 2, 3, 4, 5, 6, 7};
    int arr2[] = {3, 4, 5, 7, 8, 9, 10, 11};

    int size1 = sizeof(arr1)/sizeof(arr1[0]);
    int size2 = sizeof(arr2)/sizeof(arr2[0]);

    cout << "Array 1: ";
    for(int i=0; i<size1; i++) cout << arr1[i] << " ";
    cout << endl;

    cout << "Array 2: ";
    for(int i=0; i<size2; i++) cout << arr2[i] << " ";
    cout << endl;

    int *newArr = mergeArray(arr1, arr2, size1, size2);
    
    cout << "Merged Array: ";
    for(int i = 0; i < size1 + size2; i++) {
        cout << newArr[i] << " ";
    }
    cout << endl;

    delete[] newArr; // Prevent memory leak
    return 0;
}
