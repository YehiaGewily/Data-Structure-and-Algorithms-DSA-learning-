/**
 * @file main.cpp
 * @author Yehya
 * @brief Algorithm to reverse a string.
 * @date 2025-12-05
 * 
 * This program takes a string input from the user and prints it in reverse order.
 * Time Complexity: O(n)
 * Space Complexity: O(1) - Printing in reverse without extra storage (or O(n) if we consider the input string).
 */

#include <iostream>
#include <string>
#include <algorithm> // For std::reverse if needed

using namespace std;

int main() {
    cout << "--- String Reversal by Yehya ---" << endl;

    string str;
    cout << "Enter a string of your choice: ";
    getline(cin, str);

    cout << "Entered String: " << str << endl;

    // Method 1: Using built-in library (commented out as per original code style)
    // reverse(str.begin(), str.end()); 
    
    // Method 2: Manual reversal (Printing from end to start)
    cout << "Reversed String: ";
    for(int i = str.length() - 1; i >= 0; i--) {
        cout << str[i];
    }
    cout << endl;

    return 0;
}
