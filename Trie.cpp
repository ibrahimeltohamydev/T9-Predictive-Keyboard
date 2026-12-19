#include "Trie.h"

using namespace std;

// T9 keypad: KEYPAD[digit] = letters on that key.
// Keys 0 and 1 have no letters.
const string KEYPAD[10] = {
    "",     // 0
    "",     // 1
    "ABC",  // 2
    "DEF",  // 3
    "GHI",  // 4
    "JKL",  // 5
    "MNO",  // 6
    "PQRS", // 7
    "TUV",  // 8
    "WXYZ"  // 9
};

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

// Autocomplete: return every word that starts with 'prefix'.
// Returns an empty list if the prefix is empty, invalid, or not in the Trie.
vector<string> Trie::getSuggestions(const string& prefix) {
    vector<string> results;

    if (prefix.empty()) {
        return results;
    }

    // Step 1: walk down to the node of the last prefix letter.
    TrieNode* prefixNode = findNode(prefix);
    if (prefixNode == nullptr) {
        return results;   // no word starts with this prefix
    }

    // Step 2: DFS from that node to collect all words below it.
    collectWords(prefixNode, prefix, results);
    return results;
}

// DFS (Depth-First Search) using recursion.
// Visits children in order A..Z, so the words come out in alphabetical order.
void Trie::collectWords(TrieNode* node, string currentWord, vector<string>& results) {
    // If a word ends here, save it.
    if (node->isEndOfWord) {
        results.push_back(currentWord);
    }

    // Go deeper into every child that exists.
    for (int i = 0; i < 26; i++) {
        if (node->children[i] != nullptr) {
            char letter = 'A' + i;   // 0 -> 'A', 1 -> 'B', ...
            collectWords(node->children[i], currentWord + letter, results);
        }
    }
}

// T9 prediction: return every word whose letters match the digits exactly.
// Example: "4663" -> GONE GOOD HOME HOOD HOOF
// Returns an empty list if digits is empty or contains anything other than 2-9.
vector<string> Trie::t9Search(const string& digits) {
    vector<string> results;

    if (digits.empty()) {
        return results;
    }

    for (char d : digits) {
        if (d < '2' || d > '9') {
            return results;   // invalid input: 0, 1, letters, symbols
        }
    }

    t9Helper(root, digits, 0, "", results);
    return results;
}

// Recursive T9 traversal.
// node        = where we are in the Trie
// index       = which digit we are processing now
// currentWord = letters chosen so far
void Trie::t9Helper(TrieNode* node, const string& digits, int index,
                    string currentWord, vector<string>& results) {
    // Base case: all digits used. Keep the word only if a word ends here.
    if (index == (int)digits.size()) {
        if (node->isEndOfWord) {
            results.push_back(currentWord);
        }
        return;
    }

    // Letters on the current key, e.g. '4' -> "GHI"
    string letters = KEYPAD[digits[index] - '0'];

    for (char letter : letters) {
        TrieNode* child = node->children[letter - 'A'];

        // Pruning: no word continues with this letter, so skip this whole branch.
        if (child == nullptr) {
            continue;
        }

        t9Helper(child, digits, index + 1, currentWord + letter, results);
    }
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
