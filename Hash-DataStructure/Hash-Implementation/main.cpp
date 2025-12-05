/**
 * @file main.cpp
 * @author Yehya
 * @brief Implementation of a Hash Table using Open Addressing (Linear Probing).
 * @date 2025-12-05
 * 
 * This program implements a Hash Table from scratch, handling collisions
 * using linear probing. It supports insertion, deletion, and retrieval.
 */

#include <iostream>
#include <cstdlib>
#include <string>

using namespace std;

const int ARRAY_SIZE = 128;

/**
 * @brief Represents a single node (key-value pair) in the Hash Table.
 */
class HashNode {
public:
    int key;
    int value;

    // Constructor to store key and value.
    HashNode(int key, int value) {
        this->key = key;
        this->value = value;
    }
};

/**
 * @brief Hash Table class managing the array of HashNodes.
 */
class HashTable {
    HashNode **arr; // Array of pointers to HashNodes
public:

    HashTable() {
        arr = new HashNode*[ARRAY_SIZE]; // Allocate memory for the table
        for(int i = 0; i < ARRAY_SIZE; i++) {
            arr[i] = NULL;
        }
    }

    /**
     * @brief Hash function to map a key to an index.
     * Uses simple modulo arithmetic.
     * 
     * @param key The key to hash.
     * @return int The index in the array.
     */
    int hashFunction(int key) {
        return key % ARRAY_SIZE;
    }

    /**
     * @brief Inserts a key-value pair into the hash table.
     * Handles collisions using Linear Probing.
     * 
     * @param key The key.
     * @param value The value.
     */
    void insertElement(int key, int value) {
        int h = hashFunction(key);
        // Linear probing to find an empty slot or the existing key
        while(arr[h] != NULL && arr[h]->key != key) {
            h = hashFunction(h + 1);
        }
        if(arr[h] != NULL) {  // If key exists, update it (delete old node first)
            delete arr[h];
        }
        arr[h] = new HashNode(key, value); 
    }

    /**
     * @brief Retrieves the value associated with a key.
     * 
     * @param key The key to search for.
     * @return int The value if found, -1 otherwise.
     */
    int get(int key) {
        int h = hashFunction(key);
        while(arr[h] != NULL && arr[h]->key != key) {
            h = hashFunction(h + 1);
        }
        if(arr[h] == NULL) {
            return -1;
        }
        return arr[h]->value;
    }

    /**
     * @brief Removes a key-value pair from the hash table.
     * 
     * @param key The key to remove.
     */
    void removeValue(int key) {
        int h = hashFunction(key);
        while(arr[h] != NULL) {
            if(arr[h]->key == key) {
                break;
            }
            h = hashFunction(h + 1);
        }
        
        if(arr[h] == NULL) {
            cout << "No Element Found with key " << key << endl;
            return;
        }
        
        delete arr[h];
        arr[h] = NULL; // Important: Mark as NULL (Note: simple deletion in linear probing can break chains, ideally should use a dummy 'deleted' node)
        
        cout << "Element with key " << key << " deleted" << endl;
    }

    /**
     * @brief Displays the contents of the hash table.
     */
    void display() {
        cout << "--- Hash Table Contents ---" << endl;
        for(int i = 0; i < ARRAY_SIZE; i++) {
            if(arr[i] != NULL && arr[i]->key != -1) {
                cout << "Key: " << arr[i]->key << " -----> Value: " << arr[i]->value << endl;
            }
        }
    }
    
    // Destructor to free memory
    ~HashTable() {
        for(int i = 0; i < ARRAY_SIZE; i++) {
            if(arr[i] != NULL)
                delete arr[i];
        }
        delete[] arr;
    }

};

int main() {
    cout << "--- Hash Table Implementation by Yehya ---" << endl;

    HashTable h;
    
    cout << "Inserting elements..." << endl;
    h.insertElement(1, 1);
    h.insertElement(2, 2);
    h.insertElement(2, 3); // Update key 2
    h.insertElement(2, 8); // Update key 2 again
    h.insertElement(12, 21);

    h.display();

    cout << "\nRetrieving value for key 2: " << h.get(2) << endl;
    
    cout << "\nRemoving key 12..." << endl;
    h.removeValue(12);
    
    h.display();

    return 0;
}
