/**
 * @file main.cpp
 * @author Yehya
 * @brief Implementation of a Doubly Linked List.
 * @date 2025-12-05
 * 
 * This program implements a doubly linked list where each node has pointers
 * to both the next and previous nodes, allowing bidirectional traversal.
 */

#include <iostream>
#include <cstdlib>

using namespace std;

/**
 * @brief Represents a node in the doubly linked list.
 */
class Node {
public:
    int data;
    Node *next;
    Node *prev;
};

/**
 * @brief Class for implementing Doubly Linked List operations.
 */
class DoublyLinkedList {
    Node *head, *tail;
    int totalNodes;

public:
    DoublyLinkedList() {
        head = NULL;
        tail = NULL;
        totalNodes = 0;
    }

    /**
     * @brief Appends an element to the end of the list.
     * Time Complexity: O(1)
     * 
     * @param data The data to add.
     */
    void append(int data) {
        Node *newNode = new Node;
        newNode->data = data;
        newNode->next = newNode->prev = NULL;

        if(totalNodes == 0) {
            head = newNode;
            tail = newNode;
        }
        else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
        totalNodes++;
    }

    /**
     * @brief Prepends an element to the beginning of the list.
     * Time Complexity: O(1)
     * 
     * @param data The data to add.
     */
    void preAppend(int data) {
        if(totalNodes == 0) {
            append(data);
        }
        else {
            Node *newNode = new Node;
            newNode->data = data;
            newNode->next = head;
            newNode->prev = NULL;

            head->prev = newNode;
            head = newNode;
            totalNodes++;
        }
    }

    /**
     * @brief Inserts a node at a specific position.
     * Time Complexity: O(n)
     * 
     * @param data The data to insert.
     * @param pos The position (1-indexed).
     */
    void insertBetween(int data, int pos) {
        if(pos < 1) {
            cout << "Error: Position cannot be less than 1." << endl;
            return;
        }
        if(pos > totalNodes + 1) {
             cout << "Error: Position exceeds list size." << endl;
             return;
        }

        if(pos == 1) {
            preAppend(data);
        }
        else if(pos == totalNodes + 1) {
            append(data);
        }
        else {
            Node *newNode = new Node;
            newNode->data = data;
            
            Node *temp = head;
            for(int i = 1; i < pos; i++) {
                temp = temp->next;
            }
            // temp is now the node currently at 'pos'
            // We want to insert 'newNode' BEFORE 'temp'
            
            newNode->next = temp;
            newNode->prev = temp->prev;
            
            if(temp->prev != NULL) {
                temp->prev->next = newNode;
            }
            temp->prev = newNode;
            
            totalNodes++;
        }
    }

    /**
     * @brief Removes a node at a specific position.
     * Time Complexity: O(n)
     * 
     * @param pos The position (1-indexed).
     */
    void removeElement(int pos) {
        if(pos < 1 || pos > totalNodes) {
            cout << "Error: Invalid position." << endl;
            return;
        }

        Node *temp = head;
        if(pos == 1) {
            head = head->next;
            if(head != NULL) head->prev = NULL;
            else tail = NULL; // List became empty
            delete temp;
            totalNodes--;
            return;
        }

        for(int i = 1; i < pos; i++) {
            temp = temp->next;
        }

        if(temp != NULL) {
            if(temp->prev != NULL) temp->prev->next = temp->next;
            if(temp->next != NULL) temp->next->prev = temp->prev;
            if(temp == tail) tail = temp->prev; // Update tail if last element removed
            delete temp;
            totalNodes--;
        }
    }

    /**
     * @brief Reverses the doubly linked list.
     * Time Complexity: O(n)
     */
    void reverseList() {
        if(head == NULL) return;

        Node *current = head;
        Node *temp = NULL;

        // Swap next and prev for all nodes
        while (current != NULL) {
            temp = current->prev;
            current->prev = current->next;
            current->next = temp;
            current = current->prev; // Move to next node (which is at prev pointer now)
        }

        // Adjust head and tail
        if(temp != NULL) {
            tail = head;
            head = temp->prev;
        }
    }

    /**
     * @brief Displays the list contents.
     */
    void display() {
        if(head == NULL) {
            cout << "List is empty." << endl;
            return;
        }
        Node *temp = head;
        while(temp != NULL) {
            cout << temp->data << " <---> ";
            temp = temp->next;
        }
        cout << "NULL" << endl;
    }
    
    // Destructor
    ~DoublyLinkedList() {
        Node *current = head;
        while(current != NULL) {
            Node *next = current->next;
            delete current;
            current = next;
        }
    }
};

int main() {
    cout << "--- Doubly Linked List Implementation by Yehya ---" << endl;

    DoublyLinkedList d;
    
    cout << "Appending elements: 2, 1, 3, 4, 5" << endl;
    d.append(2);
    d.append(1);
    d.append(3);
    d.append(4);
    d.append(5);
    d.display();

    cout << "Prepending 99 and 200..." << endl;
    d.preAppend(99);
    d.preAppend(200); 
    d.display();

    cout << "Inserting 1000 at position 2..." << endl;
    d.insertBetween(1000, 2);
    d.display();
    
    cout << "Inserting 5000 at position 1..." << endl;
    d.insertBetween(5000, 1);
    d.display();

    cout << "Removing element at position 4..." << endl;
    d.removeElement(4);
    d.display();

    cout << "Reversing the list..." << endl;
    d.reverseList();
    d.display();

    return 0;
}
