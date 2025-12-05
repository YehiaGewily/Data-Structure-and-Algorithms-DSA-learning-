/**
 * @file main.cpp
 * @author Yehya
 * @brief Implementation of a Singly Linked List.
 * @date 2025-12-05
 * 
 * This program implements a singly linked list with basic operations:
 * append, prepend, insert at position, remove at position, and display.
 */

#include <iostream>
#include <cstdlib>

using namespace std;

/**
 * @brief Represents a node in the linked list.
 */
class Node {
public:
    int data;
    Node *link;
};

/**
 * @brief Class for implementing Linked List operations.
 */
class LinkedList {
    Node *head;
    Node *tail;
    int totalNodes;

public:
    LinkedList() {
        head = NULL;
        tail = NULL;
        totalNodes = 0;
    }

    /**
     * @brief Appends an element to the end of the list.
     * Time Complexity: O(1)
     * 
     * @param element The data to add.
     */
    void append(int element) {
        Node *newNode = new Node;
        newNode->data = element;
        newNode->link = NULL;

        if(head == NULL) {
            head = newNode;
            tail = newNode;
        }
        else {
            tail->link = newNode;
            tail = newNode;
        }
        totalNodes++;
    }

    /**
     * @brief Prepends an element to the beginning of the list.
     * Time Complexity: O(1)
     * 
     * @param element The data to add.
     */
    void preAppend(int element) {
        Node *newNode = new Node;
        newNode->data = element;
        newNode->link = NULL;

        if(head == NULL) {
            head = newNode;
            tail = newNode;
        }
        else {
            newNode->link = head;
            head = newNode;
        }
        totalNodes++;
    }

    /**
     * @brief Inserts a node at a specific position.
     * Time Complexity: O(n)
     * 
     * @param element The data to insert.
     * @param pos The position (0-indexed).
     */
    void insertNode(int element, int pos) {
        if(pos < 0) {
            cout << "Error: Cannot insert at negative position." << endl;
            return;
        }
        if(pos == 0){ 
            preAppend(element);
        }
        else if(pos >= totalNodes) { 
            append(element);
        }
        else {
            Node *newNode = new Node;
            Node *prev = head;
            newNode->data = element;
            newNode->link = NULL;

            for(int i = 0; i < pos - 1; i++) {
                prev = prev->link;
            }
            newNode->link = prev->link;
            prev->link = newNode;
            totalNodes++;
        }
    }

    /**
     * @brief Removes a node at a specific position.
     * Time Complexity: O(n)
     * 
     * @param pos The position (1-indexed for removal logic based on original code).
     */
    void removeNode(int pos) {
        if(pos < 1) {
            cout << "Error: Cannot remove at position < 1." << endl;
            return;
        }
        if(pos > totalNodes) {
            cout << "Error: Position exceeds list size." << endl;
            return;
        }
        
        Node *temp = head;
        if(pos == 1) {
            head = head->link;
            delete temp;
            if(totalNodes == 1) tail = NULL; // Update tail if list becomes empty
            totalNodes--;
            return;
        }
        
        for(int i = 0; temp != NULL && i < pos - 2; i++) { // Navigate to node before the one to delete
            temp = temp->link;
        }
        
        if(temp == NULL || temp->link == NULL) {
            return;
        }
        
        Node *nodeToDelete = temp->link;
        temp->link = nodeToDelete->link;
        if(nodeToDelete == tail) tail = temp; // Update tail if last element deleted
        
        delete nodeToDelete;
        totalNodes--;
    }

    /**
     * @brief Displays the linked list.
     */
    void display() {
        if(head == NULL) {
            cout << "List is empty." << endl;
            return;
        }
        Node *temp = head;
        while(temp != NULL) {
            cout << temp->data << " ---> ";
            temp = temp->link;
        }
        cout << "NULL" << endl;
    }
    
    // Destructor to free memory
    ~LinkedList() {
        Node *current = head;
        while(current != NULL) {
            Node *next = current->link;
            delete current;
            current = next;
        }
    }
};

int main() {
    cout << "--- Singly Linked List Implementation by Yehya ---" << endl;

    LinkedList l;
    
    cout << "Appending elements: 2, 4, 6, 8, 10" << endl;
    l.append(2);
    l.append(4);
    l.append(6);
    l.append(8);
    l.append(10);
    l.display();

    cout << "Inserting 3 at position 2..." << endl;
    l.insertNode(3, 2);
    l.display();
    
    cout << "Inserting 1 at position 0 (Head)..." << endl;
    l.insertNode(1, 0);
    l.display();

    cout << "Deleting node at position 4..." << endl;
    l.removeNode(4);
    l.display();

    return 0;
}
