/**
 * @file main.cpp
 * @author Yehya
 * @brief Implementation of a Queue using Two Stacks.
 * @date 2025-12-05
 * 
 * This program demonstrates how to implement a Queue (FIFO) using two Stacks (LIFO).
 * The idea is to use one stack for enqueue operations and another for dequeue operations.
 */

#include <iostream>
#include <stack>

using namespace std;

/**
 * @brief Queue class implemented using two stacks.
 */
class Queue{
    stack<int> s1, s2; // s1 for enqueue, s2 for dequeue
public:

    Queue() {}

    /**
     * @brief Adds an element to the queue.
     * Time Complexity: O(1)
     * 
     * @param data The data to add.
     */
    void enQueue(int data) {
        s1.push(data);
    }

    /**
     * @brief Removes the front element of the queue.
     * Time Complexity: Amortized O(1)
     */
    void deQueue() {
        if(s1.empty() && s2.empty()) { 
            cout << "Queue is Empty." << endl;
            return;
        }
        
        // If s2 is empty, move all elements from s1 to s2
        if(s2.empty()) { 
            while(!s1.empty()) {
                s2.push(s1.top());
                s1.pop();
            }
        }
        
        cout << "Removed Element: " << s2.top() << endl;
        s2.pop();
    }

    /**
     * @brief Returns the front element without removing it.
     * Time Complexity: Amortized O(1)
     */
    void peek() {
        if(s1.empty() && s2.empty()) {
            cout << "Queue is Empty." << endl;
            return;
        }
        
        if(s2.empty()) {
             while(!s1.empty()) {
                s2.push(s1.top());
                s1.pop();
            }
        }
        cout << "Front Element: " << s2.top() << endl;
    }

};

int main() {
    cout << "--- Queue Implementation (Two Stacks) by Yehya ---" << endl;

    Queue q;

    cout << "Enqueueing: 20, 30, 40" << endl;
    q.enQueue(20);
    q.enQueue(30);
    q.enQueue(40);
    
    q.peek();

    cout << "Dequeueing..." << endl;
    q.deQueue(); // Should remove 20
    
    q.peek(); // Should be 30

    return 0;
}
