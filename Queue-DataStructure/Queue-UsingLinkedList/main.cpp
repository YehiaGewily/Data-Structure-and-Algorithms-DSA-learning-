/**
 * @file main.cpp
 * @author Yehya
 * @brief Implementation of a Queue using a Linked List.
 * @date 2025-12-05
 * 
 * This program implements a Queue (FIFO - First In First Out) using a linked list.
 * It supports enqueue (preAppend), dequeue (removeElement), and display operations.
 */

#include <iostream>
#include <cstdio>

using namespace std;

/**
 * @brief Represents a node in the queue.
 */
class Node {
public:
    int data;
    Node *next;
};

/**
 * @brief Queue class managing the linked list nodes.
 */
class Queue {
    Node *last, *first;
    int totalElements;

public:

    Queue() {
        last = NULL;
        first = NULL;
        totalElements = 0;
    }

    /**
     * @brief Adds an element to the queue (Enqueue operation).
     * In this implementation, we add to the 'last' pointer which effectively acts as the front of the list structure used here,
     * but logically it's adding to the queue.
     * 
     * @param data The data to add.
     */
    void preAppend(int data) { 
        Node *newNode = new Node;
        newNode->data = data;
        newNode->next = NULL;

        if(first == NULL) {
            first = newNode;
            last  = newNode;
            totalElements++;
            return;
        }

        newNode->next = last;
        last = newNode;
        totalElements++;
    }

    /**
     * @brief Removes the first element added (Dequeue operation).
     * Removes the element pointed to by 'first'.
     */
    void removeElement() {
        if(first == NULL) {
            cout << "Queue is already empty." << endl;
            return;
        }
        
        // If only one element exists
        if(first == last) {
            delete first;
            first = last = NULL;
            totalElements--;
            return;
        }

        Node *temp = last;
        // Traverse to the second to last node (which points to 'first')
        while(temp->next != first) {
            temp = temp->next;
        }
        
        delete first;
        first = temp;
        first->next = NULL;
        totalElements--;
    }

    /**
     * @brief Displays the elements in the queue.
     */
    void display() {
        if(first == NULL) {
            cout << "Queue is Empty" << endl;
            return;
        }
        Node *temp = last;
        cout << "Queue: ";
        while(temp != NULL) {
            cout << temp->data << " ";
            temp = temp->next;
        }
        cout << endl;
    }
    
    // Destructor
    ~Queue() {
        Node *current = last;
        while(current != NULL) {
            Node *next = current->next;
            delete current;
            current = next;
        }
    }
};

int main() {
    cout << "--- Queue Implementation (Linked List) by Yehya ---" << endl;

    Queue q;
    
    cout << "Enqueueing: 10, 20, 30, 40, 50" << endl;
    q.preAppend(10);
    q.preAppend(20);
    q.preAppend(30);
    q.preAppend(40);
    q.preAppend(50);  
    // Note: Based on logic, 50 is added last (at 'last' pointer), 10 is at 'first'.
    // List structure: 50 -> 40 -> 30 -> 20 -> 10 (first)
    
    q.display();

    cout << "Dequeueing (Removing 10)..." << endl;
    q.removeElement(); 
    q.display();

    return 0;
}
