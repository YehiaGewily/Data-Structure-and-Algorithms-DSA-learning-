/**
 * @file main.cpp
 * @author Yehya
 * @brief Priority Queue Implementation using Linked List.
 * @date 2025-12-05
 * 
 * This program implements a Priority Queue where elements are dequeued based on their priority.
 * Lower priority number indicates higher priority (e.g., 1 is higher priority than 10).
 */

#include <iostream>
#include <cstdlib>

using namespace std;

/**
 * @brief Node class for Priority Queue.
 */
class Node {
public:
    int priority;
    int data;
    Node *next;
};

/**
 * @brief Priority Queue class.
 */
class Priority_Queue {
    Node *first;
public:

    Priority_Queue() {
        first = NULL;
    }

    // Destructor to free memory
    ~Priority_Queue() {
        Node *temp = first;
        while(temp != NULL) {
            Node *next = temp->next;
            delete temp;
            temp = next;
        }
    }

    /**
     * @brief Enqueues an element with a specific priority.
     * 
     * @param data The value to insert.
     * @param p The priority of the value (lower value = higher priority).
     */
    void enQueue(int data, int p) {
        Node *newNode = new Node;
        newNode->data = data;
        newNode->next = NULL;
        newNode->priority = p;
        
        // If queue is empty or new node has higher priority (lower value) than head
        if(first == NULL || p < first->priority) {
            newNode->next = first;
            first = newNode;
            return;
        }
        
        Node *temp = first;
        // Traverse to find the correct position
        while(temp->next != NULL && temp->next->priority <= p) {
            temp = temp->next;
        }
        newNode->next = temp->next;
        temp->next = newNode;
    }

    /**
     * @brief Dequeues the element with the highest priority.
     */
    void deQueue() {
        if(first == NULL) {
            cout << "Queue Underflow: Cannot dequeue" << endl;
            return;
        }
        Node *temp = first;
        cout << "Dequeued: " << temp->data << " (Priority: " << temp->priority << ")" << endl;
        first = first->next;
        delete temp;
    }

    /**
     * @brief Displays the priority queue.
     */
    void display() {
        if(first == NULL) {
            cout << "Queue is Empty" << endl;
            return;
        }
        Node *temp = first;
        cout << "Priority Queue: " << endl;
        while(temp != NULL) {
            cout << "Priority: " << temp->priority << ", Data: " << temp->data << endl;
            temp = temp->next;
        }
        cout << endl;
    }
};

int main() {
    cout << "--- Priority Queue Implementation by Yehya ---" << endl;
    
    Priority_Queue p;
    
    cout << "Enqueuing: (10, p3), (20, p2), (40, p1), (50, p4)" << endl;
    p.enQueue(10, 3);
    p.enQueue(20, 2);
    p.enQueue(40, 1);
    p.enQueue(50, 4);

    p.display();

    cout << "Dequeuing highest priority element..." << endl;
    p.deQueue();
    
    p.display();
    
    return 0;
}
