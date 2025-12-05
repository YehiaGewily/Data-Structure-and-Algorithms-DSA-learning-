/**
 * @file main.cpp
 * @author Yehya
 * @brief Implementation of a Dynamic Array (Vector) in C++.
 * @date 2025-12-05
 * 
 * This class mimics the behavior of the std::vector in C++ STL.
 * It supports dynamic resizing, insertion, deletion, and random access.
 */

#include <iostream>
#include <vector>

using namespace std;

class DynamicArray {
    int *arr; // Pointer to the underlying array
    int capacity; // Actual allocated memory size
    int totalNumbers; // Number of elements currently in the array

public:
    /**
     * @brief Constructor to initialize the dynamic array.
     * Initial capacity is set to 2.
     */
    DynamicArray() {
        arr = new int[2];
        capacity = 2;
        totalNumbers = 0;
    }

    /**
     * @brief Adds an element to the end of the array.
     * If the array is full, it doubles the capacity.
     * Time Complexity: Amortized O(1)
     * 
     * @param data The integer to add.
     */
    void push(int data) {
        if(totalNumbers == capacity) {
            // Array is full, need to resize
            int *temp = new int[2 * capacity];
            for(int i = 0; i < capacity; i++) {
                temp[i] = arr[i];   // Copy elements to new larger array
            }
            delete[] arr; // Free old memory
            capacity = capacity * 2;
            arr = temp; // Update pointer
        }
        arr[totalNumbers] = data;
        totalNumbers++;
    }

    /**
     * @brief Replaces the element at a specific index.
     * If index equals capacity, it appends the element.
     * 
     * @param data The new value.
     * @param index The index to update.
     */
    void push(int data, int index) {
        if(index == capacity) {
            push(data); 
        }
        else {
            arr[index] = data; 
        }
    }

    /**
     * @brief Inserts an element at a specific index, shifting subsequent elements.
     * Time Complexity: O(N)
     * 
     * @param data The value to insert.
     * @param index The position to insert at.
     */
    void insertElement(int data, int index) {
        if(index == capacity) {
            push(data);
        }
        // Shift elements to the right to make space
        for(int i = totalNumbers; i > index; i--) {
            arr[i] = arr[i - 1];
        }
        arr[index] = data;
        totalNumbers++;
    }

    /**
     * @brief Removes and returns the last element.
     * Time Complexity: O(1)
     * 
     * @return int The removed element.
     */
    int pop() {
        if (totalNumbers == 0) return -1; // Handle empty case
        int ele = arr[totalNumbers-1];
        totalNumbers--;
        return ele;
    }

    /**
     * @brief Removes an element at a specific index.
     * Time Complexity: O(N)
     * 
     * @param index The index of the element to remove.
     */
    void pop(int index) {
        if(index < totalNumbers) {
            totalNumbers--;
            // Shift elements to the left to fill the gap
            for(int j = index; j < totalNumbers; j++) {
                arr[j] = arr[j + 1];
            }
        }
    }

    /**
     * @brief Returns the element at a specific index.
     * Time Complexity: O(1)
     * 
     * @param index The index to access.
     * @return int The element at the index.
     */
    int get(int index) {
        if(index < totalNumbers) {
            return arr[index];
        }
        return -1; // Error value
    }

    /**
     * @brief Returns the current number of elements.
     * Time Complexity: O(1)
     * 
     * @return int The size of the array.
     */
    int length() {
        return totalNumbers;
    }

    /**
     * @brief Prints all elements in the array.
     * Time Complexity: O(N)
     */
    void print() {
        for(int i = 0; i < totalNumbers; i++) {
            cout << arr[i] << " ";
        }
        cout << endl;
    }
    
    // Destructor to prevent memory leaks
    ~DynamicArray() {
        delete[] arr;
    }
 };

 int main() {
    cout << "--- Dynamic Array Implementation by Yehya ---" << endl;
    
    DynamicArray a; 
    a.push(10);
    a.push(20);
    a.push(30);
    a.push(40);
    
    cout << "Initial Array: ";
    a.print();

    cout << "Inserting 50 at index 2..." << endl;
    a.insertElement(50, 2);
    cout << "Array after insertion: ";
    a.print();

    int ele = a.pop();
    cout << "Popped last element: " << ele << endl;
    cout << "Array after pop: ";
    a.print();

    cout << "Removing element at index 0..." << endl;
    a.pop(0);
    cout << "Array after deletion: ";
    a.print();

    cout << "Current size of array: " << a.length() << endl;

    return 0;
 }
