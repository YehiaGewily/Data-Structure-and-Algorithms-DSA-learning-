/**
 * @file trie.cpp
 * @author Yehya
 * @brief Trie (Prefix Tree) Implementation.
 * @date 2025-12-05
 * 
 * This program implements a Trie data structure for storing strings.
 * It supports insertion and search operations.
 */

#include <iostream>
#include <vector>
#include <string>

using namespace std;

/**
 * @brief Trie Node class.
 */
class Trie
{
public:
	bool isTerminal; // True if node represents end of a word
	Trie* children[26]; // Children for each letter 'A'-'Z'

	Trie() {
		isTerminal = false;
		for (int i = 0; i < 26; i++) {
			children[i] = NULL;
		}
	}

    // Destructor to recursively delete children
    ~Trie() {
        for (int i = 0; i < 26; i++) {
            if (children[i] != NULL) {
                delete children[i];
            }
        }
    }
};

/**
 * @brief Adds a word to the Trie.
 * 
 * @param word The word to add.
 * @param trie The root of the Trie.
 */
void add(string word, Trie* trie) {
	int n = word.size();

	for (int i = 0; i < n; i++)
	{
        int index = word[i] - 'A';
        // Basic validation for uppercase letters
        if (index < 0 || index >= 26) continue; 

		if (trie->children[index] == NULL)
		{
			trie->children[index] = new Trie();
		}
		trie = trie->children[index];
	}
	trie->isTerminal = true;
}

/**
 * @brief Searches for a word in the Trie.
 * 
 * @param word The word to search for.
 * @param trie The root of the Trie.
 * @return true If the word exists.
 * @return false If the word does not exist.
 */
bool search(string word, Trie* trie)
{
	int n = word.size();
	for (int i = 0; i < n; i++)
	{
        int index = word[i] - 'A';
        if (index < 0 || index >= 26) return false;

		if (trie->children[index] == NULL) return false;
		trie = trie->children[index];
		
	}
	return trie->isTerminal;
}

int main()
{
    cout << "--- Trie Implementation by Yehya ---" << endl;
	cout << boolalpha;

	vector<string> dict;
	dict.push_back("ARE");
	dict.push_back("AS");
	dict.push_back("DO");
	dict.push_back("DOT");
	dict.push_back("NEW");
	dict.push_back("NEWS");
	dict.push_back("NO");
	dict.push_back("NOT");

	Trie* root = new Trie();
    
    cout << "Inserting words into Trie: ";
	for (int i = 0; i < dict.size(); i++)
	{
        cout << dict[i] << " ";
		add(dict[i], root);
	}
    cout << endl;
	
    string searchWord = "NO";
    cout << "Searching for '" << searchWord << "': " << search(searchWord, root) << endl;
    
    searchWord = "YES";
    cout << "Searching for '" << searchWord << "': " << search(searchWord, root) << endl;

    delete root; // Clean up memory

	return 0;
}
