/**
 * @file b-tree.cpp
 * @author Yehya
 * @brief B-Tree Implementation.
 * @date 2025-12-05
 * 
 * This program implements a B-Tree data structure.
 * It supports insertion and search operations.
 */

#include <iostream>
#include <vector>

using namespace std;

/**
 * @brief Node structure for B-Tree.
 */
struct BTreeNode {
    vector<int> keys;
    vector<BTreeNode*> children;
    bool isLeaf;
};

/**
 * @brief B-Tree class.
 */
class BTree {
private:
    BTreeNode* root;
    int degree; // Minimum degree of the B-tree

    // Helper function to delete the tree recursively
    void deleteTree(BTreeNode* node) {
        if (node) {
            if (!node->isLeaf) {
                for (auto child : node->children) {
                    deleteTree(child);
                }
            }
            delete node;
        }
    }

public:
    BTree(int degree) {
        root = nullptr;
        this->degree = degree;
    }

    ~BTree() {
        deleteTree(root);
    }

    /**
     * @brief Inserts a key into the B-Tree.
     * 
     * @param key The key to insert.
     */
    void insert(int key) {
        if (root == nullptr) {
            root = new BTreeNode;
            root->keys.push_back(key);
            root->isLeaf = true;
        } else {
            if (root->keys.size() == (2 * degree) - 1) {
                BTreeNode* newNode = new BTreeNode;
                newNode->children.push_back(root);
                newNode->isLeaf = false;
                splitChild(newNode, 0, root);
                insertNonFull(newNode, key);
                root = newNode;
            } else {
                insertNonFull(root, key);
            }
        }
    }

    void insertNonFull(BTreeNode* node, int key) {
        int i = node->keys.size() - 1;

        if (node->isLeaf) {
            node->keys.push_back(0); // Extend the size of the vector
            while (i >= 0 && key < node->keys[i]) {
                node->keys[i + 1] = node->keys[i];
                i--;
            }
            node->keys[i + 1] = key;
        } else {
            while (i >= 0 && key < node->keys[i]) {
                i--;
            }
            i++;
            if (node->children[i]->keys.size() == (2 * degree) - 1) {
                splitChild(node, i, node->children[i]);
                if (key > node->keys[i]) {
                    i++;
                }
            }
            insertNonFull(node->children[i], key);
        }
    }

    void splitChild(BTreeNode* parentNode, int index, BTreeNode* childNode) {
        BTreeNode* newNode = new BTreeNode;
        newNode->isLeaf = childNode->isLeaf;

        parentNode->keys.insert(parentNode->keys.begin() + index, childNode->keys[degree - 1]);

        parentNode->children.insert(parentNode->children.begin() + index + 1, newNode);

        newNode->keys.assign(childNode->keys.begin() + degree, childNode->keys.end());
        childNode->keys.resize(degree - 1);

        if (!childNode->isLeaf) {
            newNode->children.assign(childNode->children.begin() + degree, childNode->children.end());
            childNode->children.resize(degree);
        }
    }

    /**
     * @brief Searches for a key in the B-Tree.
     * 
     * @param key The key to search for.
     */
    void search(int key) {
        if (root == nullptr) {
            cout << "B-tree is empty." << endl;
            return;
        }

        BTreeNode* result = searchNode(root, key);
        if (result == nullptr) {
            cout << "Key " << key << " not found." << endl;
        } else {
            cout << "Key " << key << " found." << endl;
        }
    }

    BTreeNode* searchNode(BTreeNode* node, int key) {
        int i = 0;
        while (i < node->keys.size() && key > node->keys[i]) {
            i++;
        }

        if (i < node->keys.size() && key == node->keys[i]) {
            return node;
        } else if (node->isLeaf) {
            return nullptr;
        } else {
            return searchNode(node->children[i], key);
        }
    }
};

int main() {
    cout << "--- B-Tree Implementation by Yehya ---" << endl;

    BTree btree(3); // Create a B-tree with minimum degree 3

    cout << "Inserting: 10, 20, 5, 15, 30" << endl;
    btree.insert(10);
    btree.insert(20);
    btree.insert(5);
    btree.insert(15);
    btree.insert(30);

    cout << "Searching for 5..." << endl;
    btree.search(5); // Key 5 found
    
    cout << "Searching for 25..." << endl;
    btree.search(25); // Key 25 not found

    return 0;
}
