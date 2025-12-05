/**
 * @file main.cpp
 * @author Yehya
 * @brief Recursive String Reversal.
 * @date 2025-12-05
 * 
 * This program reverses a string using recursion by swapping characters
 * from the ends towards the center.
 */

#include <iostream>
#include <string>
#include <algorithm> // For swap

using namespace std;

/**
 * @brief Reverses a string recursively.
 * 
 * @param line The string to reverse (passed by reference).
 * @param i The current index being processed (default is 0).
 */
void stringReverse(string &line, int i = 0) {
    int n = line.length();
    if(i == n/2) {  
        // Base case: if we reach the middle, the string is fully reversed.
        return;
    }
    else {
        swap(line[i], line[n - 1 - i]); // Swap characters at symmetric positions
        stringReverse(line, i + 1); // Recursive call for the next index
    }
}

int main()
{
    cout << "--- Recursive String Reversal by Yehya ---" << endl;

    string line;
    cout << "Enter a string to reverse: ";
    getline(cin, line);

    stringReverse(line);
    
    cout << "Reversed String: " << line << endl;
    
    return 0;
}
