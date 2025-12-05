/**
 * @file main.cpp
 * @author Yehya
 * @brief Stack Implementation using Array.
 * @date 2025-12-05
 * 
 * This program implements a Stack data structure using a dynamic array.
 * It supports push, pop, peek, and display operations.
 */

#include <iostream>
#include <cstdlib>

#define SIZE 128

using namespace std;

/**
 * @brief Stack class using dynamic array.
 */
class Stack {
    int top;
    int *arr;
public:
    Stack() {
        top = -1;
        arr = new int[SIZE];
    }

    /**
     * @brief Pushes an element onto the stack.
     * 
     * @param data The value to push.
     */
    void push(int data) {
        if(top >= SIZE - 1) { // Check for overflow
            cout << "Stack Overflow: Cannot push " << data << endl;
            return;
        }
        top = top + 1;
        arr[top] = data;
    }

    /**
     * @brief Pops an element from the stack.
     * 
     * @return int The popped element, or -1 if empty.
     */
    int pop() {
        if(top == -1) {
            cout << "Stack Underflow: Cannot pop" << endl;
            return -1;
        }
        int data = arr[top];
        top--;
        return data;
    }

    /**
     * @brief Returns the top element without removing it.
     * 
     * @return int The top element.
     */
    int peek() {
        if (top == -1) {
            cout << "Stack is Empty" << endl;
            return -1;
        }
        return arr[top];
    }

    /**
     * @brief Displays the stack elements.
     */
    void display() {
        if(top >= 0) {
            cout << "Stack elements (Top to Bottom): ";
            for(int i = top; i >= 0; i--) {
                cout << arr[i] << " ";
            }
            cout << endl;
        }
        else {
            cout << "Stack is Empty" << endl;
        }
    }
    
    // Destructor to free memory
    ~Stack() {
        delete[] arr;
    }
};

int main() {
    cout << "--- Stack Implementation (Array) by Yehya ---" << endl;

    Stack s;
    
    cout << "Pushing: 20, 30, 40, 50, 60" << endl;
    s.push(20);
    s.push(30);
    s.push(40);
    s.push(50);
    s.push(60);

    cout << "Popping top element: " << s.pop() << endl;
    
    s.display();
    
    return 0;
}
