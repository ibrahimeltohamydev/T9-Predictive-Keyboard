#ifndef TRIE_H
#define TRIE_H

#include <string>
#include <vector>

// One node of the Trie.
// Each node can have up to 26 children (one for each letter A-Z).
struct TrieNode {
    TrieNode* children[26];   // children[0] = 'A', children[1] = 'B', ... children[25] = 'Z'
    bool isEndOfWord;         // true if a complete word ends at this node

    TrieNode() {
        for (int i = 0; i < 26; i++) {
            children[i] = nullptr;   // no children yet
        }
        isEndOfWord = false;
    }
};

// The Trie (prefix tree).
// It expects UPPERCASE letters A-Z only.
class Trie {
public:
    Trie();    // constructor: creates the empty root node
    ~Trie();   // destructor: frees every node

    bool insert(const std::string& word);        // true if added, false if duplicate/invalid
    bool search(const std::string& word);        // true if word is a complete word
    bool startsWith(const std::string& prefix);  // true if any word begins with prefix

    std::vector<std::string> getSuggestions(const std::string& prefix); // all words starting with prefix

    std::vector<std::string> t9Search(const std::string& digits);       // all words matching T9 digits (2-9)

private:
    TrieNode* root;

    TrieNode* findNode(const std::string& text); // walks down the Trie letter by letter
    void deleteNode(TrieNode* node);             // recursively deletes a node and its children

    // DFS: collects every complete word below 'node'.
    // currentWord = the letters on the path from the root to 'node'.
    void collectWords(TrieNode* node, std::string currentWord, std::vector<std::string>& results);

    // T9 recursion: follows only the letters of digits[index], skipping paths that do not exist.
    void t9Helper(TrieNode* node, const std::string& digits, int index,
                  std::string currentWord, std::vector<std::string>& results);
};

#endif
