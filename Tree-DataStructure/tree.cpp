/**
 * @file tree.cpp
 * @author Yehya
 * @brief Generic Tree Implementation.
 * @date 2025-12-05
 * 
 * This program implements a generic tree data structure where each node can have multiple children.
 * It includes various traversals (Pre-order, Post-order, Level-wise) and utility functions
 * like counting nodes, finding height, and printing nodes at a specific level.
 */

#include <iostream>
#include <vector>
#include <queue>
#include <algorithm> // For max

using namespace std;

/**
 * @brief Generic Tree Node class.
 * 
 * @tparam T Type of data stored in the node.
 */
template<typename T>
class TreeNode {
public:
	T data;
	vector<TreeNode<T>*> children;

	TreeNode(T data)
	{
		this->data = data;
	}

    // Destructor to recursively delete children
	~TreeNode() {
		for (size_t i = 0; i < children.size(); i++) {
			delete children[i];
		}
	}
};

/**
 * @brief Takes input recursively to build the tree.
 * 
 * @return TreeNode<int>* Root of the constructed tree.
 */
TreeNode<int>* takeInput() {
	int rootData;
	cout << "Enter data: ";
	cin >> rootData;
	TreeNode<int>* root = new TreeNode<int>(rootData);
	
	int n;
	cout << "Enter number of children of " << rootData << ": ";
	cin >> n;

	for (int i = 0; i < n; i++)
	{
		TreeNode<int>* child = takeInput();
		root->children.push_back(child);
	}

	return root;
}

/**
 * @brief Takes input level-wise to build the tree.
 * 
 * @return TreeNode<int>* Root of the constructed tree.
 */
TreeNode<int>* takeInputLevelWise() {
	int rootData;
	cout << "Enter the root data: ";
	cin >> rootData;
	TreeNode<int>* root = new TreeNode<int>(rootData);

	queue<TreeNode<int>*> q;
	q.push(root);

	while (!q.empty())
	{
		TreeNode<int>* front = q.front();
		q.pop();
		
        cout << "Enter number of children of " << front->data << ": ";
		int n;
		cin >> n;

		for (int i = 0; i < n; i++)
		{
			int childData;
			cout << "Enter the " << i + 1 << "th child of " << front->data << ": ";
			cin >> childData;
			TreeNode<int>* child = new TreeNode<int>(childData);
			q.push(child);
			front->children.push_back(child);
		}
	}
	return root; 
}

/**
 * @brief Prints the tree recursively.
 * 
 * @param root Root of the tree.
 */
void printTree(TreeNode<int>* root)
{
    if (root == nullptr) return;

	cout << root->data << ": ";

	for (size_t i = 0; i < root->children.size(); i++)
	{
		cout << root->children[i]->data << ", ";
	}
	cout << endl;

	for (size_t i = 0; i < root->children.size(); i++)
	{
		printTree(root->children[i]);
	}
}

/**
 * @brief Prints the tree level-wise.
 * 
 * @param root Root of the tree.
 */
void printTreeLevelWise(TreeNode<int>* root)
{
    if (root == nullptr) return;

	queue<TreeNode<int>*> q;
	q.push(root);

	while (!q.empty())
	{
		TreeNode<int>* front = q.front();
		q.pop();

		cout << front->data << ": ";
		for (size_t i = 0; i < front->children.size(); i++)
		{
			cout << front->children[i]->data << ", ";
            q.push(front->children[i]);
		}
		cout << endl;
	}
}

/**
 * @brief Prints the tree in Pre-order.
 * 
 * @param root Root of the tree.
 */
void printPreOrder(TreeNode<int>* root)
{
	if (root == NULL) {
		return;
	}

	cout << root->data << " ";

	for (size_t i = 0; i < root->children.size(); i++)
	{
		printPreOrder(root->children[i]);
	}
}

/**
 * @brief Prints the tree in Post-order.
 * 
 * @param root Root of the tree.
 */
void printPostOrder(TreeNode<int>* root)
{
    if (root == NULL) {
		return;
	}

	for (size_t i = 0; i < root->children.size(); i++)
	{
		printPostOrder(root->children[i]);
	}
	cout << root->data << " ";
}

/**
 * @brief Counts the total number of nodes in the tree.
 * 
 * @param root Root of the tree.
 * @return int Total number of nodes.
 */
int countNodes(TreeNode<int>* root)
{
	if (root == NULL)
	{
		return 0;
	}
	int ans = 1;
	for (size_t i = 0; i < root->children.size(); i++)
	{
		ans += countNodes(root->children[i]);
	}
	return ans;
}

/**
 * @brief Calculates the height of the tree.
 * 
 * @param root Root of the tree.
 * @return int Height of the tree.
 */
int heightOfTree(TreeNode<int>* root)
{
	if (root == NULL)
	{
		return 0;
	}

	int mx = 0;
	for (size_t i = 0; i < root->children.size(); i++)
	{
		mx = max(mx, heightOfTree(root->children[i]));
	}
	return mx + 1;
}

/**
 * @brief Prints nodes at level K.
 * 
 * @param root Root of the tree.
 * @param k Level to print.
 */
void printAtLevelK(TreeNode<int>* root, int k)
{
	if (root == NULL) {
		return;
	}

	if (k == 0) {
		cout << root->data << " ";
        return;
	}

	for (size_t i = 0; i < root->children.size(); i++)
	{
		printAtLevelK(root->children[i], k - 1);
	}
}

/**
 * @brief Counts the number of leaf nodes.
 * 
 * @param root Root of the tree.
 * @return int Number of leaf nodes.
 */
int countLeafNodes(TreeNode<int>* root)
{
    if (root == NULL) return 0;

	if (root->children.size() == 0) {
		return 1;
	}

	int ans = 0;
	for (size_t i = 0; i < root->children.size(); i++) {
		ans += countLeafNodes(root->children[i]); 
	}
	return ans;
}

/**
 * @brief Deletes the entire tree.
 * 
 * @param root Root of the tree.
 */
void deleteTree(TreeNode<int>* root)
{
    // Since destructor recursively deletes children, we just need to delete root.
    // However, if we want a manual function without relying on destructor for some reason:
	if (root == NULL) {
		return;
	}

	for (size_t i = 0; i < root->children.size(); i++)
	{
		deleteTree(root->children[i]);
	}
	delete root;
}

int main()
{
    cout << "--- Generic Tree Implementation by Yehya ---" << endl;
    cout << "Constructing tree level-wise..." << endl;
    // Example Input: 1 3 2 3 4 2 5 6 2 7 8 0 0 0 0 0 0
	
	TreeNode<int>* root = takeInputLevelWise();
	
    cout << "\nTree Structure (Level-Wise):" << endl;
	printTreeLevelWise(root);
	
    cout << "\nHeight of the tree: " << heightOfTree(root) << endl;
	
    int k = 2;
    cout << "Nodes at Level " << k << ": ";
	printAtLevelK(root, k);
    cout << endl;
    
    cout << "Total Nodes: " << countNodes(root) << endl;
    cout << "Leaf Nodes: " << countLeafNodes(root) << endl;

    // Clean up
    delete root; // Will recursively delete children due to destructor

	return 0;
}
