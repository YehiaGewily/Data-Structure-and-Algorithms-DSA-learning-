/**
 * @file main.cpp
 * @author Yehya
 * @brief Fibonacci Series generation using Recursion and Iteration.
 * @date 2025-12-05
 * 
 * This program demonstrates two ways to generate the Fibonacci series:
 * 1. Recursive approach (O(2^n))
 * 2. Iterative approach (O(n))
 * 
 * Fibonacci Series: 0, 1, 1, 2, 3, 5, 8, ...
 */

#include <iostream>
#include <cstdlib>

using namespace std;

/**
 * @brief Generates the nth Fibonacci number using recursion.
 * 
 * @param num The index of the Fibonacci number to generate.
 * @return int The nth Fibonacci number.
 */
int fibonacci(int num) {
    if(num == 0) {
        return 0;
    }
    else if(num == 1) {
        return 1;
    }
    else {
        return(fibonacci(num - 1) + fibonacci(num - 2));
    }
}

int main() {
    cout << "--- Fibonacci Series Generator by Yehya ---" << endl;

    int num = 10; // Number of elements to generate
    int i; 

    cout << "Recursive Method:" << endl;
    for(i = 0; i < num; i++) {
        cout << fibonacci(i) << " ";
    }
    cout << endl;

    cout << "\nIterative Method:" << endl;
    int a = 0, b = 1, sum = 0;
    
    if(num >= 1) cout << a;
    if(num >= 2) cout << ", " << b;
    
    for(int i = 2; i < num; i++) {
        sum = a + b;
        cout << ", " << sum;
        a = b;
        b = sum;
    }
    cout << endl;

    return 0;
}
