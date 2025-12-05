/**
 * @file main.cpp
 * @author Yehya
 * @brief Depth First Search (DFS) implementation.
 * @date 2025-12-05
 * 
 * This program implements the DFS algorithm for graph traversal using recursion.
 * It uses an adjacency matrix to represent the graph.
 */

#include <iostream>
#include <cstring>
#include <vector>

using namespace std;

const int V = 4; // Number of vertices

/**
 * @brief Recursive utility function for DFS traversal.
 * 
 * @param graph Adjacency matrix of the graph.
 * @param visited Array to keep track of visited nodes.
 * @param s Current source vertex.
 */
void DFSUtil(int graph[V][V], bool visited[], int s)
{
	visited[s] = true;
	cout << s << " ";
	
	for (int i = 0; i < V; i++)
	{
	    // If there is an edge and the neighbor is not visited
		if (graph[s][i] == 1 && !visited[i])
		{
			DFSUtil(graph, visited, i);
		}
	}
}

/**
 * @brief Wrapper function to initialize visited array and start DFS.
 * 
 * @param graph Adjacency matrix.
 * @param s Starting vertex.
 */
void DFS(int graph[V][V], int s)
{
	bool visited[V];
	memset(visited, 0, sizeof(visited)); // Initialize all as not visited
	
	cout << "DFS Traversal starting from vertex " << s << ": ";
	DFSUtil(graph, visited, s);
	cout << endl;
}

int main()
{
    cout << "--- Depth First Search (DFS) by Yehya ---" << endl;

	int graph[V][V] = {
	    {0, 1, 1, 0}, 
	    {0, 0, 1, 0}, 
	    {1, 0, 0, 1}, 
	    {0, 0, 0, 1}
	}; // Adjacency matrix representation

	DFS(graph, 2);

	return 0;
}
