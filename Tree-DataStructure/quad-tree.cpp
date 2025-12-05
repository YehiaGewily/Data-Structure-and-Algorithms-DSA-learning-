/**
 * @file quad-tree.cpp
 * @author Yehya
 * @brief QuadTree Implementation for Image Compression/Representation.
 * @date 2025-12-05
 * 
 * This program demonstrates a QuadTree construction for a grid (representing an image).
 * It includes both sequential and parallel construction methods.
 * Note: OpenCV headers are included but not strictly used in the core logic shown, 
 * assuming this is part of a larger project or for future extension.
 */

#include <iostream>
#include <vector>
#include <thread>
#include <chrono>

// OpenCV headers (kept as per original file, though not used in core logic below)
#include <opencv2/opencv.hpp>
#include <opencv2/imgproc/imgproc.hpp>
#include <opencv2/highgui/highgui.hpp>
#include <opencv2/objdetect/objdetect.hpp>

using namespace std;

/**
 * @brief Node structure for QuadTree.
 */
struct Node {
    int val;
    bool isLeaf;
    Node* topLeft;
    Node* topRight;
    Node* bottomLeft;
    Node* bottomRight;

    Node() : val(0), isLeaf(false), topLeft(nullptr), 
        topRight(nullptr), bottomLeft(nullptr), 
        bottomRight(nullptr) {}
};

/**
 * @brief QuadTree class.
 */
class QuadTree {
public:
    // Helper to check if all values in the subgrid are the same
    bool sameVal(vector<vector<int>>& grid, int x, int y, int size) {
        for (auto i = x; i < x + size; i++) {
            for (auto j = y; j < y + size; j++) {
                if (grid[i][j] != grid[x][y]) {
                    return false;
                }
            }
        }
        return true;
    }

    // Recursive function to build the tree
    void rec(Node* root, vector<vector<int>>& grid, int x, int y, int size) {
        if (sameVal(grid, x, y, size)) {
            root->val = grid[x][y];
            root->isLeaf = true;
            return;
        }

        const auto new_size = size / 2;

        root->topLeft = new Node();
        rec(root->topLeft, grid, x, y, new_size);

        root->topRight = new Node();
        rec(root->topRight, grid, x, y + new_size, new_size);

        root->bottomLeft = new Node();
        rec(root->bottomLeft, grid, x + new_size, y, new_size);

        root->bottomRight = new Node();
        rec(root->bottomRight, grid, x + new_size, y + new_size, new_size);
    }

    /**
     * @brief Constructs the QuadTree sequentially.
     * 
     * @param grid The input grid.
     * @return Node* The root of the QuadTree.
     */
    Node* constructSequential(vector<vector<int>>& grid) {
        const auto n = grid.size();
        auto root = new Node();

        auto start_time = chrono::high_resolution_clock::now();

        rec(root, grid, 0, 0, n);

        auto end_time = chrono::high_resolution_clock::now();
        auto duration = chrono::duration_cast<chrono::microseconds>(end_time - start_time);

        cout << "Time taken for sequential construction: " << duration.count() << " microseconds" << endl;

        return root;
    }

    /**
     * @brief Constructs the QuadTree in parallel using threads.
     * 
     * @param grid The input grid.
     * @return Node* The root of the QuadTree.
     */
    Node* constructParallel(vector<vector<int>>& grid) {
        const auto n = grid.size();
        auto root = new Node();

        auto start_time = chrono::high_resolution_clock::now();

        // Construct the quad tree in parallel
        thread tl([&] { root->topLeft = new Node(); rec(root->topLeft, grid, 0, 0, n / 2); });
        thread tr([&] { root->topRight = new Node(); rec(root->topRight, grid, 0, n / 2, n / 2); });
        thread bl([&] { root->bottomLeft = new Node(); rec(root->bottomLeft, grid, n / 2, 0, n / 2); });
        thread br([&] { root->bottomRight = new Node(); rec(root->bottomRight, grid, n / 2, n / 2, n / 2); });

        // Wait for all threads to finish
        tl.join();
        tr.join();
        bl.join();
        br.join();

        auto end_time = chrono::high_resolution_clock::now();
        auto duration = chrono::duration_cast<chrono::microseconds>(end_time - start_time);

        cout << "Time taken for parallel construction: " << duration.count() << " microseconds" << endl;

        return root;
    }
    
    // Helper to delete tree
    void deleteTree(Node* node) {
        if (node) {
            deleteTree(node->topLeft);
            deleteTree(node->topRight);
            deleteTree(node->bottomLeft);
            deleteTree(node->bottomRight);
            delete node;
        }
    }
};

int main()
{
    cout << "--- QuadTree Implementation by Yehya ---" << endl;
    
    // Create a large grid to demonstrate performance difference
    // Using a smaller size for demonstration purposes to avoid excessive memory usage in this environment
    int gridSize = 1024; 
    cout << "Initializing grid of size " << gridSize << "x" << gridSize << "..." << endl;
    vector<vector<int>> grid(gridSize, vector<int>(gridSize, 1));

    QuadTree quadTree;

    cout << "Starting Sequential Construction..." << endl;
    Node* rootSequential = quadTree.constructSequential(grid);

    cout << "Starting Parallel Construction..." << endl;
    Node* rootParallel = quadTree.constructParallel(grid);
    
    // Clean up memory
    quadTree.deleteTree(rootSequential);
    quadTree.deleteTree(rootParallel);

    return 0;
}
