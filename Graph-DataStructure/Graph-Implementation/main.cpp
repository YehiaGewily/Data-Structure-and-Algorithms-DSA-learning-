/**
 * @file main.cpp
 * @author Yehya
 * @brief Directed Graph implementation using Adjacency List (STL).
 * @date 2025-12-05
 * 
 * This program demonstrates how to represent a directed graph using 
 * an adjacency list with std::vector.
 */

#include <iostream>
#include <vector>

using namespace std;

/**
 * @brief Adds a directed edge from source to destination.
 * 
 * @param adj Array of vectors representing the adjacency list.
 * @param src Source vertex.
 * @param dest Destination vertex.
 */
void addEdge(vector<int> adj[], int src, int dest)
{
	adj[src].push_back(dest);
}

/**
 * @brief Prints the adjacency list representation of the graph.
 * 
 * @param adj Array of vectors representing the adjacency list.
 * @param vertices Number of vertices in the graph.
 */
void printGraph(vector<int> adj[], int vertices)
{
    cout << "\n--- Adjacency List Representation ---" << endl;
	for (int i = 0; i < vertices; i++)
	{
		cout << "Vertex " << i << ":";
		for (auto x : adj[i])
		    cout << " -> " << x;
		cout << endl;
	}
}

int main()
{
    cout << "--- Directed Graph Implementation by Yehya ---" << endl;

	int V = 5; // Number of vertices
	vector<int> adj[V];
	
	// Adding edges
	addEdge(adj, 0, 1);
	addEdge(adj, 0, 4);
	addEdge(adj, 1, 2);
	addEdge(adj, 1, 3);
	addEdge(adj, 1, 4);
	addEdge(adj, 2, 3);
	addEdge(adj, 3, 4);
	
	printGraph(adj, V);
	
	return 0;
}
