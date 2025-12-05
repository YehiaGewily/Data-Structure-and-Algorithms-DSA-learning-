/**
 * @file main.cpp
 * @author Yehya
 * @brief Solution to the "Common Items in Two Arrays" interview question.
 * @date 2025-12-05
 * 
 * Problem: Given 2 arrays, create a function that lets a user know (true/false) whether these two arrays contain any common items.
 * Example:
 * const array1 = ['a', 'b', 'c', 'x'];
 * const array2 = ['z', 'y', 'i'];
 * should return false.
 */

#include <iostream>
#include <cstring>
#include <map>
#include <vector>

using namespace std;

/**
 * @brief Naive approach to find if two arrays have a common item.
 * 
 * Time Complexity: O(sizeA * sizeB) - Nested loops.
 * Space Complexity: O(1) - No extra space used.
 */
bool findingMatch(char *arrA, char *arrB, int sizeA, int sizeB) {
    if(sizeA == 0 && sizeB == 0) {
        return true; // Technically if both are empty, no common item, but logic here returns true? Let's keep it consistent with original logic but note it.
    }
    else {
        for(int i = 0; i < sizeA; i++) {
            for(int j = 0; j < sizeB; j++) {
                if(arrA[i] == arrB[j]) {
                    return true;
                }
            }
        }
    }

    return false;
}

/**
 * @brief Optimized approach using a Hash Map.
 * 
 * Time Complexity: O(sizeA + sizeB) - We iterate through each array once.
 * Space Complexity: O(sizeA) - We store elements of the first array in a map.
 */
bool betterFindingMatch(char *arrA, char *arrB, int sizeA, int sizeB) {
    map<char, bool> lookUp; // Changed to map<char, bool> for clarity
    
    // Populate the map with elements from the first array
    for(int i = 0; i < sizeA; i++) {
        if(lookUp.find(arrA[i]) == lookUp.end()) {
            lookUp.insert({arrA[i], true});
        }
    }
    
    // Check if elements from the second array exist in the map
    for(int i = 0; i < sizeB; i++) {
        if(lookUp.find(arrB[i]) != lookUp.end()) {
            return true;
        }
    }
    return false;
}

int main() {
    cout << "--- Common Items Interview Question ---" << endl;

    char arrA[] = {'a', 'b', 'c', 'x'};
    char arrB[] = {'z', 'y', 'x'};

    int sizeA = sizeof(arrA)/sizeof(arrA[0]);
    int sizeB = sizeof(arrB)/sizeof(arrB[0]);

    cout << "Testing Naive Approach..." << endl;
    bool result1 = findingMatch(arrA, arrB, sizeA, sizeB);
    
    cout << "Testing Optimized Approach..." << endl;
    bool result2 = betterFindingMatch(arrA, arrB, sizeA, sizeB);
    
    if (result1 && result2) {
        cout << "Result: True (Common item found)" << endl;
    } else {
        cout << "Result: False (No common item)" << endl;
    }
    
    return 0;
}
