/**
 * @file main.cpp
 * @author Yehya
 * @brief Linear Search Algorithm implementation.
 * @date 2025-12-05
 * 
 * This program implements the Linear Search algorithm to find an element in an array.
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 */

#include <iostream>

using namespace std;

/**
 * @brief Performs linear search on an array.
 * 
 * @param arr The array to search.
 * @param n The size of the array.
 * @param key The element to search for.
 * @return int The index of the element if found, otherwise -1.
 */
int linearSearch(int arr[], int n, int key) {
    for(int i = 0; i < n; i++) {
        if(arr[i] == key) {
            return i;
        }
    }
    return -1;
}

int main() {
    cout << "--- Linear Search Algorithm by Yehya ---" << endl;

    int arr[] = {1, 2, 3, 4, 5, 5, 5, 6, 4};
    int n = sizeof(arr)/sizeof(arr[0]);

    cout << "Array: ";
    for(int i=0; i<n; i++) cout << arr[i] << " ";
    cout << endl;

    int keyToSearch = 10;
    cout << "Searching for: " << keyToSearch << endl;
    
    int foundIndex = linearSearch(arr, n, keyToSearch);

    if(foundIndex >= 0) {
        cout << "Element " << keyToSearch << " is at index " << foundIndex << endl;
    } else {
        cout << "Element " << keyToSearch << " not found" << endl;
    }
    
    return 0;
}
