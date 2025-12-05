/**
 * @file main.cpp
 * @author Yehya
 * @brief Algorithm to find the first recurring character/number in an array.
 * @date 2025-12-05
 * 
 * This program uses a Hash Map to find the first element that repeats in an array.
 * Time Complexity: O(n)
 * Space Complexity: O(n)
 */

#include <iostream>
#include <map>
#include <vector>

using namespace std;

int main() {
    cout << "--- First Recurring Character Finder by Yehya ---" << endl;

    map<int, int> m;
    int arr[] = {1, 2, 3, 4, 5, 6, 4, 5, 2, 3, 4};
    int sizeArr = sizeof(arr)/sizeof(arr[0]);

    cout << "Input Array: ";
    for(int x : arr) cout << x << " ";
    cout << endl;

    bool found = false;
    for(int i = 0; i < sizeArr; i++) {
        if(m.find(arr[i]) == m.end()) {
            m[arr[i]] = 1; // Store element in map
        }
        else {
            cout << "First Recurring Element: " << arr[i] << endl;
            found = true;
            break; // Stop after finding the first one
        }
    }

    if (!found) {
        cout << "No recurring elements found." << endl;
    }

    return 0;
}
