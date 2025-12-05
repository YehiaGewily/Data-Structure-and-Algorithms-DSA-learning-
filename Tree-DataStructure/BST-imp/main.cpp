/**
 * @file main.cpp
 * @author Yehya
 * @brief Binary Search Tree (BST) Implementation.
 * @date 2025-12-05
 * 
 * This program implements a Binary Search Tree (BST) using a linked list structure.
 * It supports insertion, deletion, lookup, and display (in-order traversal) operations.
 */

#include <iostream>
#include <stack>

using namespace std;

/**
 * @brief Node class for BST.
 */
class Node {
public:
    int data;
    Node *right;
    Node *left;
};

/**
 * @brief Binary Search Tree class.
 */
class binarySearchTree {
    Node *root;

    // Helper to recursively delete nodes
    void deleteTree(Node* node) {
        if (node) {
            deleteTree(node->left);
            deleteTree(node->right);
            delete node;
        }
    }

public:
    binarySearchTree() {
        root = NULL;
    }

    ~binarySearchTree() {
        deleteTree(root);
    }

    /**
     * @brief Inserts a new node into the BST.
     * 
     * @param data The value to insert.
     */
    void insertNode(int data) {
        Node *newNode = new Node;
        Node *temp = root; // Pointer to traverse the tree
        Node *x = NULL; // Trailing pointer of temp

        newNode->data = data;
        newNode->left = newNode->right = NULL;

        while(temp != NULL) {
            x = temp;
            if(data < temp->data)
                temp = temp->left;
            else
                temp = temp->right;
        }

        if(x == NULL)   // If tree is empty
            root = newNode;
        else if(data < x->data)
            x->left = newNode;
        else
            x->right = newNode;
    }

    /**
     * @brief Deletes a node from the BST.
     * 
     * @param data The value to delete.
     */
    void deleteNode(int data) {
        if(root == NULL) {
            cout << "Tree Empty: Cannot delete " << data << endl;
            return;
        }
        Node *temp = root; // Pointer for traversing
        Node *parent = NULL; // Parent pointer

        while(temp != NULL) {
            if(data < temp->data) {
                parent = temp;
                temp = temp->left;
            }
            else if(data > temp->data) {
                parent = temp;
                temp = temp->right;
            }
            else {
                // Node found
                
                // Case 1: Leaf node
                if(temp->left == NULL && temp->right == NULL) {
                    // cout << "Deleting leaf node: " << data << endl;
                    if (parent == NULL) { // Deleting root which is also leaf
                        root = NULL;
                    } else if (parent->left == temp) {
                        parent->left = NULL;
                    } else {
                        parent->right = NULL;
                    }
                    delete temp;
                    return;
                }
                // Case 2: Node with one child
                else if(temp->left == NULL || temp->right == NULL) {
                    // cout << "Deleting node with one child: " << data << endl;
                    Node* child = (temp->left != NULL) ? temp->left : temp->right;
                    
                    if (parent == NULL) { // Deleting root
                        root = child;
                    } else if(parent->left == temp) {
                        parent->left = child;
                    } else {
                        parent->right = child;
                    }
                    delete temp;
                    return;
                }
                // Case 3: Node with two children
                else {
                    // cout << "Deleting node with two children: " << data << endl;
                    // Find in-order successor (smallest in right subtree)
                    Node *t = temp->right;
                    Node *parentT = temp;
                    
                    while(t->left != NULL) {
                        parentT = t;
                        t = t->left;
                    }
                    
                    // Replace data
                    temp->data = t->data;
                    
                    // Delete successor
                    if (parentT->left == t) {
                        parentT->left = t->right;
                    } else {
                        parentT->right = t->right;
                    }
                    delete t;
                    return;
                }
            }
        }
        cout << "Node " << data << " not found to delete." << endl;
    }

    /**
     * @brief Checks if a value exists in the BST.
     * 
     * @param data The value to search for.
     * @return true If found.
     * @return false If not found.
     */
    bool lookup(int data) {
        if(root == NULL) {
            return false;
        }
        Node *temp = root;
        while(temp != NULL) {
            if(temp->data > data) {
                temp = temp->left;
            }
            else if(temp->data < data) {
                temp = temp->right;
            }
            else {
                return true;
            }
        }
        return false;
    }

    /**
     * @brief Displays the BST using in-order traversal (iterative).
     */
    void display() {
        if (root == NULL) {
            cout << "Tree is empty." << endl;
            return;
        }
        
        stack<Node *> s;
        Node *temp = root;

        cout << "In-order Traversal: ";
        while(temp != NULL || !s.empty()) {
            while(temp != NULL) {
                s.push(temp);
                temp = temp->left;
            }
            temp = s.top();
            s.pop();
            
            cout << temp->data << " ";
            
            temp = temp->right;
        }
        cout << endl;
    }
};

int main() {
    cout << "--- Binary Search Tree Implementation by Yehya ---" << endl;
    
    binarySearchTree b;
    /*    20
         /  \
        10   30
       /    /  \
      1    25  40   tree structure */

    cout << "Inserting nodes: 20, 10, 30, 25, 40, 1" << endl;
    b.insertNode(20);
    b.insertNode(10);
    b.insertNode(30);
    b.insertNode(25);
    b.insertNode(40);
    b.insertNode(1);

    b.display();

    cout << "Deleting node 30..." << endl;
    b.deleteNode(30);
    
    b.display();

    return 0;
}
