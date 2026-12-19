#ifndef DICTIONARY_H
#define DICTIONARY_H

#include <string>
#include "Trie.h"

// Shared helpers used by BOTH the console program (main.cpp) and the GUI (gui.cpp).

// The dictionary file used for loading and saving words.
const std::string DICTIONARY_FILE = "dictionary.txt";

// ---------- Input helpers ----------
std::string trimSpaces(std::string text);          // "  cat  " -> "cat"
std::string toUpperCase(std::string text);         // "Hello" -> "HELLO"
bool isValidWord(const std::string &word);          // not empty, letters A-Z only
bool isValidDigits(const std::string &digits);      // not empty, digits 2-9 only

// ---------- Dictionary file ----------
int loadDictionary(Trie &trie, const std::string &filename);        // returns number of words added
bool saveWord(const std::string &word, const std::string &filename); // appends one word to the file

#endif
