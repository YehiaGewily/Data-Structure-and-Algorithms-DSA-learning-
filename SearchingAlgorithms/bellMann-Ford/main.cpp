/**
 * @file main.cpp
 * @author Yehya
 * @brief Bellman-Ford Algorithm implementation.
 * @date 2025-12-05
 * 
 * This program implements the Bellman-Ford algorithm to find the shortest path 
 * from a source vertex to all other vertices in a graph. It can handle negative weights.
 * Time Complexity: O(VE)
 */

#include <iostream>
#include <climits>

using namespace std;

/**
 * @brief Represents an edge in the graph.
 */
class Edge {
public:
    int src, dest, weight;
};

/**
 * @brief Graph class to represent a connected, directed and weighted graph.
 */
class Graph {
    int V, E; // V -> number of nodes, E -> number of edges

public:
    Edge *edge; // Array of edges

    Graph(int V, int E) {
        this->V = V;
        this->E = E;
        edge = new Edge[E];
    }

    /**
     * @brief Displays the calculated shortest distances.
     * 
     * @param dist Array of distances.
     * @param V Number of vertices.
     */
    void displayResult(int dist[], int V) {
        cout << "Vertex \t Distance from Source" << endl;
        for(int i = 0; i < V; i++) {
            cout << i << " \t " << dist[i] << endl;
        }
    }

    /**
     * @brief Executes the Bellman-Ford algorithm.
     * 
     * @param src The source vertex.
     */
    void bellmannFord(int src) {
        int dist[V];

        // Initialize distances from src to all other vertices as INFINITE
        for(int i = 0; i < V; i++) {
            dist[i] = INT_MAX;
        }
        dist[src] = 0; 

        // Relax all edges |V| - 1 times.
        for(int i = 0; i < V - 1; i++) {
            for(int j = 0; j < E; j++) {
                int u = edge[j].src;
                int v = edge[j].dest;
                int weight = edge[j].weight;

                if(dist[u] != INT_MAX && dist[u] + weight < dist[v]) {
                    dist[v] = dist[u] + weight;
                }
            }
        }

        // Check for negative weight cycles.
        for(int j = 0; j < E; j++) {
            int u = edge[j].src;
            int v = edge[j].dest;
            int weight = edge[j].weight;

            if(dist[u] != INT_MAX && dist[u] + weight < dist[v]) {
                cout << "Graph contains negative weight cycle" << endl;
                return;
            }
        }
        
        displayResult(dist, V);
    }
    
    // Destructor
    ~Graph() {
        delete[] edge;
    }
};

int main() {
    cout << "--- Bellman-Ford Algorithm by Yehya ---" << endl;

    int V = 5; // Number of vertices in graph
    int E = 8; // Number of edges in graph
    Graph graph(V, E);

    // add edge 0-1 (or A-B in above figure)
    graph.edge[0].src = 0;
    graph.edge[0].dest = 1;
    graph.edge[0].weight = -1;

    // add edge 0-2 (or A-C in above figure)
    graph.edge[1].src = 0;
    graph.edge[1].dest = 2;
    graph.edge[1].weight = 4;

    // add edge 1-2 (or B-C in above figure)
    graph.edge[2].src = 1;
    graph.edge[2].dest = 2;
    graph.edge[2].weight = 3;

    // add edge 1-3 (or B-D in above figure)
    graph.edge[3].src = 1;
    graph.edge[3].dest = 3;
    graph.edge[3].weight = 2;

    // add edge 1-4 (or B-E in above figure)
    graph.edge[4].src = 1;
    graph.edge[4].dest = 4;
    graph.edge[4].weight = 2;

    // add edge 3-2 (or D-C in above figure)
    graph.edge[5].src = 3;
    graph.edge[5].dest = 2;
    graph.edge[5].weight = 5;

    // add edge 3-1 (or D-B in above figure)
    graph.edge[6].src = 3;
    graph.edge[6].dest = 1;
    graph.edge[6].weight = 1;

    // add edge 4-3 (or E-D in above figure)
    graph.edge[7].src = 4;
    graph.edge[7].dest = 3;
    graph.edge[7].weight = -3;

    graph.bellmannFord(0);

    return 0;
}
