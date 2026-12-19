// T9 Predictive Text Keyboard - console program.
// Loads dictionary.txt into a Trie and shows a menu.

#include <iostream>
#include <string>
#include <vector>
#include "Trie.h"
#include "Dictionary.h"

using namespace std;

// ---------- Console input ----------

// Show a prompt, read a whole line, and remove spaces at the start and end.
string readInput(const string &prompt)
{
    cout << prompt;

    string line;
    getline(cin, line);

    return trimSpaces(line); // shared helper from Dictionary.cpp
}

// ---------- Adding words (console messages) ----------

// Add one word typed by the user, and tell them what happened.
// Returns true only if the word was actually added.
bool addWord(Trie &trie, const string &input)
{
    string word = toUpperCase(input);

    if (!isValidWord(word))
    {
        cout << "Invalid word \"" << input << "\": use letters A-Z only." << endl;
        return false;
    }

    if (!trie.insert(word))
    {
        cout << "\"" << word << "\" already exists." << endl;
        return false;
    }

    cout << "\"" << word << "\" was added." << endl;
    return true;
}

// ---------- Display ----------

// Print a list of suggestions on one line, or a message if the list is empty.
void printSuggestions(const vector<string> &words)
{
    if (words.empty())
    {
        cout << "No suggestions found." << endl;
        return;
    }

    cout << "Suggestions (" << words.size() << "): ";
    for (const string &w : words)
    {
        cout << w << " ";
    }
    cout << endl;
}

void printMenu()
{
    cout << endl;
    cout << "===== T9 Predictive Keyboard =====" << endl;
    cout << "1. Insert a new word" << endl;
    cout << "2. Search for a word" << endl;
    cout << "3. Autocomplete (type a prefix)" << endl;
    cout << "4. T9 prediction (type digits)" << endl;
    cout << "5. Exit" << endl;
}

// ---------- Menu options ----------

void insertOption(Trie &trie)
{
    string input = readInput("Enter a word to add: ");

    // Save only words that were really added (not invalid words or duplicates).
    if (addWord(trie, input))
    {
        if (saveWord(toUpperCase(input), DICTIONARY_FILE))
        {
            cout << "Saved to " << DICTIONARY_FILE << "." << endl;
        }
    }
}

void searchOption(Trie &trie)
{
    string input = readInput("Enter a word to search: ");
    string word = toUpperCase(input);

    if (!isValidWord(word))
    {
        cout << "Invalid word: use letters A-Z only." << endl;
    }
    else if (trie.search(word))
    {
        cout << "\"" << word << "\" is in the dictionary." << endl;
    }
    else if (trie.startsWith(word))
    {
        cout << "\"" << word << "\" is NOT a word, but some words start with it." << endl;
    }
    else
    {
        cout << "\"" << word << "\" is NOT in the dictionary." << endl;
    }
}

void autocompleteOption(Trie &trie)
{
    string input = readInput("Enter a prefix: ");
    string prefix = toUpperCase(input);

    if (!isValidWord(prefix))
    {
        cout << "Invalid prefix: use letters A-Z only." << endl;
        return;
    }

    printSuggestions(trie.getSuggestions(prefix));
}

void t9Option(Trie &trie)
{
    cout << "Keypad: 2=ABC 3=DEF 4=GHI 5=JKL 6=MNO 7=PQRS 8=TUV 9=WXYZ" << endl;
    string digits = readInput("Enter digits: ");

    if (!isValidDigits(digits))
    {
        cout << "Invalid input: use digits 2-9 only." << endl;
        return;
    }

    printSuggestions(trie.t9Search(digits));
}

// ---------- Main program ----------

int main()
{
    Trie trie;

    if (loadDictionary(trie, DICTIONARY_FILE) == 0)
    {
        cout << "Warning: the dictionary is empty. You can still add words with option 1." << endl;
    }

    while (true)
    {
        printMenu();
        string choice = readInput("Choice: ");

        if (!cin)
        {
            break; // input was closed (for example Ctrl+Z), so stop safely
        }

        if (choice == "1")
        {
            insertOption(trie);
        }
        else if (choice == "2")
        {
            searchOption(trie);
        }
        else if (choice == "3")
        {
            autocompleteOption(trie);
        }
        else if (choice == "4")
        {
            t9Option(trie);
        }
        else if (choice == "5")
        {
            break;
        }
        else
        {
            cout << "Invalid choice: enter a number from 1 to 5." << endl;
        }
    }

    cout << "Goodbye!" << endl;
    return 0;
}
