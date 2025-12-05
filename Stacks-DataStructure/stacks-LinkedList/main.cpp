/**
 * @file main.cpp
 * @author Yehya
 * @brief Stack Implementation using Linked List.
 * @date 2025-12-05
 * 
 * This program implements a Stack data structure using a singly linked list.
 * It supports push, pop, and display operations.
 */

#include <iostream>
#include <cstdlib>

using namespace std;

/**
 * @brief Node class for the linked list.
 */
class Node {
public:
    int data;
    Node *next;
};

/**
 * @brief Stack class using Linked List.
 */
class Stack {
    Node *top; // Pointer to the top element
    int totalNodes; // Count of elements in the stack

public:
    Stack() {
        top = nullptr;
        totalNodes = 0;
    }

    /**
     * @brief Pushes an element onto the stack.
     * Time Complexity: O(1)
     * 
     * @param data The value to push.
     */
    void push(int data) {
        Node *newNode = new Node;
        newNode->data = data;
        newNode->next = nullptr;
        
        if(top == nullptr) {
            top = newNode;
        } else {
            newNode->next = top;
            top = newNode;
        }
        totalNodes++;
    }

    /**
     * @brief Pops an element from the stack.
     * Time Complexity: O(1)
     */
    void pop() {
        if(top == nullptr) {
            cout << "Stack Underflow: Stack is empty" << endl;
            return;
        }
        Node *curr = top;
        cout << "Popped: " << top->data << endl;
        top = top->next;
        delete curr; // Free memory
        totalNodes--;
    }

    /**
     * @brief Displays the stack elements.
     * Time Complexity: O(n)
     */
    void display() {
        if(top == nullptr) {
            cout << "Stack is Empty" << endl;
            return;
        }
        Node *temp = top;
        cout << "Stack elements (Top to Bottom): ";
        while(temp != nullptr) {
            cout << temp->data << " ";
            temp = temp->next;
        }
        cout << endl;
    }

    // Destructor to free memory
    ~Stack() {
        Node *current = top;
        while (current != nullptr) {
            Node *next = current->next;
            delete current;
            current = next;
        }
    }
};

int main() {
    cout << "--- Stack Implementation (Linked List) by Yehya ---" << endl;

    Stack s;
    
    cout << "Pushing: 10, 20, 30" << endl;
    s.push(10);
    s.push(20);
    s.push(30);

    cout << "Popping top element..." << endl;
    s.pop();  // Removes 30
    
    s.display();

    return 0;
}
