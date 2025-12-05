/**
 * @file main.cpp
 * @author Yehya
 * @brief Dijkstra's Shortest Path Algorithm implementation.
 * @date 2025-12-05
 * 
 * This program implements Dijkstra's algorithm to find the shortest path 
 * from a source vertex to all other vertices in a graph with non-negative edge weights.
 * It uses an adjacency matrix representation.
 */

#include <iostream>
#include <climits>
#include <cstdio>

using namespace std;

#define V 9 // Maximum number of vertices

/**
 * @brief Finds the vertex with the minimum distance value among the set of 
 * vertices not yet included in the shortest path tree.
 * 
 * @param dist Array holding the shortest distance from source to each vertex.
 * @param visited Array tracking included vertices.
 * @return int Index of the vertex with minimum distance.
 */
int minDistance(int dist[], bool visited[]) {
    int minimum = INT_MAX, min_index;

    for(int i = 0; i < V; i++) {
        if(visited[i] == false && dist[i] <= minimum) {
            minimum = dist[i];
            min_index = i;
        }
    }
    return min_index;
}

/**
 * @brief Implements Dijkstra's algorithm for a graph represented using adjacency matrix.
 * 
 * @param graph The adjacency matrix of the graph.
 * @param src The source vertex.
 */
void dijkstra(int graph[V][V], int src) {
    int dist[V]; // Holds the shortest distance from src to i
    bool visited[V]; // visited[i] will be true if vertex i is included in shortest path tree

    // Initialize all distances as INFINITE and visited[] as false
    for(int i = 0; i < V; i++) {
        dist[i] = INT_MAX; 
        visited[i] = false;
    }

    // Distance of source vertex from itself is always 0
    dist[src] = 0;

    // Find shortest path for all vertices
    for(int i = 0; i < V - 1; i++) {
        // Pick the minimum distance vertex from the set of vertices not yet processed.
        int u = minDistance(dist, visited);
        
        // Mark the picked vertex as processed
        visited[u] = true;
        
        // Update dist value of the adjacent vertices of the picked vertex.
        for(int j = 0; j < V; j++) {
            // Update dist[j] only if is not in visited, there is an edge from u to j,
            // and total weight of path from src to j through u is smaller than current value of dist[j]
            if(!visited[j] && graph[u][j] && dist[u] != INT_MAX && dist[u] + graph[u][j] < dist[j]) {
                dist[j] = dist[u] + graph[u][j];
            }
        }
    }

    // Print the constructed distance array
    cout << "Vertex \t\t Distance from Source" << endl;
    for (int i = 0; i < V; i++)
        printf("%d \t\t %d\n", i, dist[i]);
}

int main() {
    cout << "--- Dijkstra's Algorithm by Yehya ---" << endl;

    /* Let us create the example graph discussed above */
    int graph[V][V] = { 
        { 0, 4, 0, 0, 0, 0, 0, 8, 0 },
        { 4, 0, 8, 0, 0, 0, 0, 11, 0},
        { 0, 8, 0, 7, 0, 4, 0, 0, 2 },
        { 0, 0, 7, 0, 9, 14, 0, 0, 0},
        { 0, 0, 0, 9, 0, 10, 0, 0, 0},
        { 0, 0, 4, 14, 10, 0, 2, 0, 0},
        { 0, 0, 0, 0, 0, 2, 0, 1, 6 },
        { 8, 11, 0, 0, 0, 0, 1, 0, 7},
        { 0, 0, 2, 0, 0, 0, 6, 7, 0 }
    };

    dijkstra(graph, 0); // 0 represents source node
    
    return 0;
}
