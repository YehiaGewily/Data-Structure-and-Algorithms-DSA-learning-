/**
 * @file main.cpp
 * @author Yehya
 * @brief Solution to the "Pair Sum" interview question (Google).
 * @date 2025-12-05
 * 
 * Problem: Given an ORDERED integer array, return the pair of numbers whose sum adds to some number k. If not found, return false.
 * Note: We cannot have pairs of same index numbers.
 */

#include <iostream>
#include <cstdlib>
#include <tuple>
#include <unordered_set>

using namespace std;

/**
 * @brief Naive approach to find a pair with a given sum.
 * 
 * Time Complexity: O(n^2) - Nested loops check every pair.
 * Space Complexity: O(1) - Constant extra space.
 */
tuple<int, int> checkForPairs(int *arr, int sizeOfArr, int sum) {
    for(int i = 0; i < sizeOfArr - 1; i++) {
        for(int j = i + 1; j < sizeOfArr; j++) {
            if((arr[i] + arr[j]) == sum ) {
                return make_tuple(arr[i], arr[j]);
            }
        }
    }
    return make_tuple(false, false); // Using 0 or -1 might be better than 'false' for ints, but sticking to original logic
}

/**
 * @brief Optimized approach for SORTED arrays using Two Pointers.
 * 
 * Time Complexity: O(n) - We traverse the array at most once.
 * Space Complexity: O(1) - Constant extra space.
 */
tuple<int, int> betterCheckForPairs(int *arr, int sizeOfArr, int sum) {
    int low = 0, high = sizeOfArr - 1;
    while(low < high) {
        int temp = arr[low] + arr[high];
        if(temp > sum) {
           high--;
        }
        else if(temp < sum) {
            low++;
        }
        else {
            return make_tuple(arr[low], arr[high]);
        }
    }
    return make_tuple(false, false);
}

/**
 * @brief Approach for UNSORTED arrays using a Hash Set.
 * 
 * Time Complexity: O(n) - We iterate through the array once.
 * Space Complexity: O(n) - We store visited elements in a set.
 */
tuple<int, int> usingUnsortedArray(int *arr, int sizeOfArr, int sum) {
    unordered_set<int> comp;
    for(int i = 0; i < sizeOfArr; i++) {
        int target = sum - arr[i];
        if(comp.find(target) != comp.end()) {
            return make_tuple(arr[i], target);
        }
        comp.insert(arr[i]);
    }
    return make_tuple(false, false);
}

int main() {
    int arr1[] = {1, 2, 3, 9};
    int arr2[] = {1, 2, 4, 4};
    int arr3[] = {1, 2, 4, 5, 0, 2};
    int sum = 8;
    int x, y;

    int n1 = sizeof(arr1)/sizeof(arr1[0]);
    int n2 = sizeof(arr2)/sizeof(arr2[0]);
    int n3 = sizeof(arr3)/sizeof(arr3[0]);

    cout << "--- Google Interview Question: Pair Sum ---" << endl;

    cout << "\n[Naive Approach] Checking arr1..." << endl;
    tie(x, y) = checkForPairs(arr1, n1, sum);
    cout << "Result: " << x << ", " << y << endl;

    cout << "\n[Naive Approach] Checking arr2..." << endl;
    tie(x, y) = checkForPairs(arr2, n2, sum);
    cout << "Result: " << x << ", " << y << endl;

    cout << "\n[Two Pointers Approach] Checking arr2 (Sorted)..." << endl;
    tie(x, y) = betterCheckForPairs(arr2, n2, sum);
    cout << "Result: " << x << ", " << y << endl;

    cout << "\n[Hash Set Approach] Checking arr3 (Unsorted)..." << endl;
    tie(x, y) = usingUnsortedArray(arr3, n3, sum);
    cout << "Result: " << x << ", " << y << endl;
    
    return 0;
}
