#include "Trie.h"

using namespace std;

// Constructor: an empty Trie is just one empty root node.
Trie::Trie() {
    root = new TrieNode();
}

// Destructor: free all memory when the Trie is destroyed.
Trie::~Trie() {
    deleteNode(root);
}

// Insert a word into the Trie.
// Returns true if the word was added, false if it was empty, invalid, or already present.
bool Trie::insert(const string& word) {
    if (word.empty()) {
        return false;
    }

    // Check every character BEFORE creating any nodes,
    // so an invalid word does not leave half a path behind.
    for (char c : word) {
        if (c < 'A' || c > 'Z') {
            return false;
        }
    }

    TrieNode* current = root;

    for (char c : word) {
        int index = c - 'A';   // 'A' -> 0, 'B' -> 1, ..., 'Z' -> 25

        // If there is no node for this letter yet, create one.
        if (current->children[index] == nullptr) {
            current->children[index] = new TrieNode();
        }

        // Move down to the child.
        current = current->children[index];
    }

    // We reached the last letter of the word.
    if (current->isEndOfWord) {
        return false;   // duplicate: word already exists
    }

    current->isEndOfWord = true;
    return true;
}

// Follow the letters of 'text' from the root.
// Returns the node of the last letter, or nullptr if the path does not exist.
TrieNode* Trie::findNode(const string& text) {
    TrieNode* current = root;

    for (char c : text) {
        if (c < 'A' || c > 'Z') {
            return nullptr;   // invalid character: cannot be in the Trie
        }

        int index = c - 'A';

        if (current->children[index] == nullptr) {
            return nullptr;   // path stops here: no word continues with this letter
        }

        current = current->children[index];
    }

    return current;
}

// A word is found only if its path exists AND the last node is marked as end of word.
bool Trie::search(const string& word) {
    TrieNode* node = findNode(word);
    return node != nullptr && node->isEndOfWord;
}

// A prefix is found if its path exists (isEndOfWord does not matter).
bool Trie::startsWith(const string& prefix) {
    if (prefix.empty()) {
        return false;
    }
    return findNode(prefix) != nullptr;
}

// Delete a node and everything below it (post-order: children first, then the node).
void Trie::deleteNode(TrieNode* node) {
    if (node == nullptr) {
        return;
    }

    for (int i = 0; i < 26; i++) {
        deleteNode(node->children[i]);
    }

    delete node;
}
