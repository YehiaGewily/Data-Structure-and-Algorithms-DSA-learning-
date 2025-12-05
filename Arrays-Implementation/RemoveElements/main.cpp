/**
 * @file main.cpp
 * @author Yehya
 * @brief Algorithm to remove specific elements from an array.
 * @date 2025-12-05
 * 
 * This program removes all instances of a specific value from a vector
 * in-place and returns the new size.
 * Time Complexity: O(n)
 * Space Complexity: O(1) - In-place removal.
 */

#include <iostream>
#include <vector>

using namespace std;

/**
 * @brief Removes all occurrences of val from the vector.
 * 
 * @param v Reference to the vector.
 * @param val The value to remove.
 */
void removeElements(vector<int>& v, int val) {
    int c = 0; // Pointer for the position of the next non-val element
    for(int i = 0; i < v.size(); i++) {
        if(v[i] != val) {
            v[c++] = v[i];
        }
    }
    
    // Optional: Resize the vector to remove the trailing elements
    // v.resize(c); 
    // But based on the original code, it just prints up to 'c'

    cout << "Modified Array: ";
    for(int i = 0; i < c; i++) {
        cout << v[i] << " ";
    }
    cout << endl;
    cout << "New Length: " << c << endl;
}

int main() {
    cout << "--- Remove Elements by Yehya ---" << endl;

    vector<int> vect;
    int ele, num;
    
    cout << "Enter 10 elements: " << endl;
    for(int i = 0; i < 10; i++) {
        cout << "Element " << i + 1 << ": ";
        cin >> ele;
        vect.push_back(ele);
    }

    cout << "Enter Element to be deleted: ";
    cin >> num;

    cout << "\nOriginal Array: ";
    for(int x : vect) cout << x << " ";
    cout << endl;

    removeElements(vect, num);

    return 0;
}
