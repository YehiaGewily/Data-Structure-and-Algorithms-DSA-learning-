/**
 * @file main.cpp
 * @author Yehya
 * @brief Algorithm to move all zeroes to the end of the array.
 * @date 2025-12-05
 * 
 * This program takes an array of integers and moves all 0s to the end
 * while maintaining the relative order of the non-zero elements.
 * Time Complexity: O(n)
 * Space Complexity: O(1) - In-place operation.
 */

#include <iostream>
#include <vector>

using namespace std;

/**
 * @brief Moves zeroes to the end of the vector.
 * 
 * @param v Reference to the vector of integers.
 */
void moveZeroes(vector<int>& v) {
    int lastNonZeroFoundAt = 0;
    
    // If the current element is not 0, then we need to
    // append it just in front of the last non 0 element we found. 
    for(int i = 0; i < v.size(); i++) {
        if(v[i] != 0) {
            v[lastNonZeroFoundAt++] = v[i];
        }
    }
    
    // After we have finished processing new elements,
    // all the non-zero elements are already at beginning of array.
    // We just need to fill remaining array with 0's.
    while(lastNonZeroFoundAt < v.size()){
        v[lastNonZeroFoundAt++] = 0;
    }

    cout << "Modified Array: ";
    for(int i = 0; i < v.size(); i++) {
        cout << v[i] << " ";
    }
    cout << endl;
}

int main() {
    cout << "--- Move Zeroes to End by Yehya ---" << endl;

    vector<int> vect;
    int ele;
    
    cout << "Enter 10 elements (include some zeroes): " << endl;
    for(int i = 0; i < 10; i++) {
        cout << "Element " << i + 1 << ": ";
        cin >> ele;
        vect.push_back(ele);
    }

    cout << "\nOriginal Array: ";
    for(int x : vect) cout << x << " ";
    cout << endl;

    moveZeroes(vect);

    return 0;
}
