#include "Dictionary.h"

#include <iostream>
#include <fstream>

using namespace std;

// ---------- Input helpers ----------

// Remove spaces at the start and the end of the text.
string trimSpaces(string text)
{
    while (!text.empty() && text[0] == ' ')
    {
        text.erase(0, 1); // remove first character
    }
    while (!text.empty() && text[text.size() - 1] == ' ')
    {
        text.pop_back(); // remove last character
    }
    return text;
}

// Convert every lowercase letter a-z to uppercase. Other characters stay the same.
string toUpperCase(string text)
{
    for (int i = 0; i < (int)text.size(); i++)
    {
        if (text[i] >= 'a' && text[i] <= 'z')
        {
            text[i] = text[i] - 'a' + 'A'; // 'b' - 'a' = 1, then 'A' + 1 = 'B'
        }
    }
    return text;
}

// A valid word is not empty and contains only the letters A-Z.
// (Call toUpperCase first.)
bool isValidWord(const string &word)
{
    if (word.empty())
    {
        return false;
    }
    for (char c : word)
    {
        if (c < 'A' || c > 'Z')
        {
            return false;
        }
    }
    return true;
}

// Valid T9 input is not empty and contains only the digits 2-9.
bool isValidDigits(const string &digits)
{
    if (digits.empty())
    {
        return false;
    }
    for (char d : digits)
    {
        if (d < '2' || d > '9')
        {
            return false;
        }
    }
    return true;
}

// ---------- Dictionary file ----------

// Append one word to the end of the dictionary file, so it is still there next time.
// Returns true if the word was saved.
bool saveWord(const string &word, const string &filename)
{
    ofstream file(filename, ios::app); // ios::app = add to the end, keep existing words

    if (!file.is_open())
    {
        cout << "Warning: could not save \"" << word << "\" to \"" << filename << "\"." << endl;
        return false;
    }

    file << word << endl;
    file.close();
    return true;
}

// Load words from a text file (one word per line) into the Trie.
// Returns how many new words were added. Returns 0 if the file cannot be opened.
int loadDictionary(Trie &trie, const string &filename)
{
    ifstream file(filename);

    if (!file.is_open())
    {
        cout << "Error: could not open \"" << filename << "\"." << endl;
        return 0;
    }

    int added = 0;
    int duplicates = 0;
    int invalid = 0;
    string word;

    // ">>" reads one word at a time and skips spaces and empty lines.
    while (file >> word)
    {
        string upper = toUpperCase(word);

        if (!isValidWord(upper))
        {
            cout << "Skipped invalid word: " << word << endl;
            invalid++;
        }
        else if (trie.insert(upper))
        {
            added++;
        }
        else
        {
            duplicates++;
        }
    }

    file.close();

    cout << "Loaded " << added << " words from \"" << filename << "\" ("
         << duplicates << " duplicates, " << invalid << " invalid skipped)." << endl;
    return added;
}
