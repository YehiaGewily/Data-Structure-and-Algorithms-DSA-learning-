/**
 * @file main.cpp
 * @author Yehya
 * @brief Recursive implementation of Factorial calculation.
 * @date 2025-12-05
 * 
 * This program calculates the factorial of a number using recursion.
 * Factorial of n (n!) = n * (n-1) * ... * 1.
 */

#include <iostream>
#include <cstdlib>

using namespace std;

/**
 * @brief Calculates the factorial of a number recursively.
 * 
 * @param num The number to calculate factorial for.
 * @return int The factorial of the number. Returns -1 for negative input.
 */
int factorial(int num) {
    if(num < 0) {
        return -1; // Error code for negative input
    }
    if(num == 0 || num == 1) {
        return 1;
    } else {
        return num * factorial(num - 1); // Recursive step
    }
}

int main() {
    cout << "--- Recursive Factorial Calculator by Yehya ---" << endl;

    int num = 10;
    int fact = factorial(num);

    if (fact == -1) {
        cout << "Error: Factorial is not defined for negative numbers." << endl;
    } else {
        cout << "Factorial of " << num << " is " << fact << endl;
    }
    
    return 0;
}
