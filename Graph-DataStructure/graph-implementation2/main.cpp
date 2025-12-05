/**
 * @file main.cpp
 * @author Yehya
 * @brief Graph implementation using Adjacency List with custom Node struct.
 * @date 2025-12-05
 * 
 * This program demonstrates a low-level implementation of a directed graph
 * using custom linked list nodes instead of STL containers.
 */

#include <iostream>
using namespace std;

// Data structure to store Adjacency list nodes
struct Node {
	int val;
	Node* next;
};

// Data structure to store graph edges
struct Edge {
	int src, dest;
};

class Graph
{
	int N;  // number of nodes in the graph

	// Function to allocate new node of Adjacency List
	Node* getAdjListNode(int dest, Node* head)
	{
		Node* newNode = new Node;
		newNode->val = dest;
		newNode->next = head;

		return newNode;
	}


public:

	// An array of pointers to Node to represent adjacency list
	Node **head;
	
	// Constructor
	Graph(Edge edges[], int n, int N) {
		head = new Node*[N]();
		this->N = N;

		// initialize head pointer for all vertices
		for (int i = 0; i < N; i++)
			head[i] = nullptr;

		// add edges to the directed graph
		for (int i = 0; i < n; i++) {
			int src = edges[i].src;
			int dest = edges[i].dest;
			Node* newNode = getAdjListNode(dest, head[src]); // inserting at the beginning
			head[src] = newNode;
		}
	}
	
	// Destructor to free memory
	~Graph() {
		for (int i = 0; i < N; i++) {
			Node* current = head[i];
			while (current != nullptr) {
				Node* temp = current;
				current = current->next;
				delete temp;
			}
		}
		delete[] head;
	}
};

// print all neighboring vertices of given vertex
void printList(Node* ptr) {
	while (ptr != nullptr) {
		cout << " -> " << ptr->val << " ";
		ptr = ptr->next;
	}
	cout << endl;
}

int main() {
    cout << "--- Custom Graph Implementation by Yehya ---" << endl;

	// array of graph edges as per above diagram.
	Edge edges[] = {
		// pair (src, dest) represents edge from src to dest
		{ 0, 1 }, { 1, 2 }, { 2, 0 }, { 2, 1 },
		{ 3, 2 }, { 4, 5 }, { 5, 4 }
	};

	int N = 6; // Number of vertices
	int n = sizeof(edges)/sizeof(edges[0]); // Number of edges

	Graph graph(edges, n, N);

    cout << "Adjacency List of the Graph:" << endl;
	for (int i = 0; i < N; i++) {
		cout << "Vertex " << i;
		printList(graph.head[i]);
	}

	return 0;
}
