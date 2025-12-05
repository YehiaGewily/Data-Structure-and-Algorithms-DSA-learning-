/**
 * @file main.cpp
 * @author Yehya
 * @brief Breadth First Search (BFS) implementation.
 * @date 2025-12-05
 * 
 * This program implements the BFS algorithm for graph traversal using a Queue.
 * It assumes vertices are 0-indexed integers.
 */

#include <iostream>
#include <list>
#include <vector>
#include <cstring>

using namespace std;

/**
 * @brief Graph class using Adjacency List.
 */
class Graph {
    int vertices; // Number of vertices
    list<int> *adj; // Adjacency list

public:
    Graph(int v) {
        this->vertices = v;
        adj = new list<int>[vertices];
    }

    /**
     * @brief Adds a directed edge from 'from' to 'to'.
     * 
     * @param from Source vertex.
     * @param to Destination vertex.
     */
    void addEdges(int from, int to) {
        adj[from].push_back(to);
    }

    /**
     * @brief Performs BFS traversal starting from a given source vertex.
     * 
     * @param s Source vertex.
     */
    void bfs(int s) {
        bool *visited = new bool[vertices]; 
        memset(visited, false, vertices); // Initialize all as not visited

        list<int> q; // Queue for BFS
        
        visited[s] = true; // Mark source as visited
        q.push_back(s);
        
        cout << "BFS Traversal starting from vertex " << s << ": ";

        list<int>::iterator i;

        while(!q.empty()) {
            s = q.front();
            cout << s << " ";
            q.pop_front();

            // Get all adjacent vertices of the dequeued vertex s
            // If a adjacent has not been visited, then mark it visited and enqueue it
            for(i = adj[s].begin(); i != adj[s].end(); ++i) {
                if(!visited[*i]) {
                    visited[*i] = true;
                    q.push_back(*i);
                }
            }
        }
        cout << endl;
        delete[] visited;
    }
    
    // Destructor to free memory
    ~Graph() {
        delete[] adj;
    }
};

int main() {
    cout << "--- Breadth First Search (BFS) by Yehya ---" << endl;

    Graph g(4);

    g.addEdges(0, 1);
    g.addEdges(1, 2);
    g.addEdges(2, 3);
    g.addEdges(3, 0);

    g.bfs(0);

    return 0;
}
