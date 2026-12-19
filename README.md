# T9 Predictive Keyboard Using Trie

A C++17 project that predicts words from phone-keypad digits (T9), like the keyboards on old keypad phones.
The words are stored in a **Trie (prefix tree)**, so searching takes `O(L)` time, where L is the length of the word.

The project has two programs that share the same logic:

- **Console program** (`main.exe`): a numbered menu.
- **GUI program** (`t9_gui.exe`): a window with a 12-key keypad, built with FLTK.

## Features

| Feature | Example |
|---|---|
| **T9 prediction**: type digits, get the matching words | `4663` → GONE, GOOD, HOME, HOOD, HOOF |
| **Autocomplete**: type the start of a word, get every word that begins with it | `HO` → HOME, HOOD, HOOF, HOW |
| **Insert**: add a new word, which is saved to `dictionary.txt` | `OMAR` → added and saved |
| **Search**: check if a word exists | `CAR` = a word · `CA` = only a prefix · `CX` = not found |

## Use case scenario

**Who the users are.** People who type on a device that has only a 12-key number pad: basic keypad phones (still sold cheaply and used by many older people), and similar keypads such as TV remotes and kiosk keypads.
Our main user is **Mr. Hassan**, 62, retired. He uses a cheap keypad phone because smartphones confuse him.

**Where and when.** At home in the evening. His son sends him a message: *"Where are you?"* and Mr. Hassan wants to reply **HOME**.

**The problem without our project.** On a normal keypad phone he must use *multi-tap*, pressing a key several times to reach each letter:

| Letter | Key presses |
|---|---|
| H | `4` `4` |
| O | `6` `6` `6` |
| M | wait (same key as O), then `6` |
| E | `3` `3` |

That is **8 presses and a pause for one short word**. He makes mistakes, it takes a long time, and he often gives up and calls instead.

**Step by step with our project:**

1. He opens the keyboard (in our prototype, `t9_gui.exe`). It loads the words from `dictionary.txt` and shows `Loaded 71 words from dictionary.txt`.
2. He presses **4, 6, 6, 3**: only **one press per letter**.
3. The list shows **GONE, GOOD, HOME, HOOD, HOOF**, and he picks **HOME**. He needed **4 presses instead of 8**.
4. If he remembers how a word starts, he types it in the Autocomplete box: `HO` shows **HOME, HOOD, HOOF, HOW**.
5. His grandson's name **OMAR** is not in the dictionary. He types it in the Word box and presses **Insert**: `"OMAR" was added and saved to dictionary.txt.`
   From now on, pressing **6, 6, 2, 7** suggests OMAR, even after the program is restarted.
6. If he is not sure a word exists, he presses **Search**, and the program tells him whether it is a word, only the start of a word, or not in the dictionary.

**The result.** Fewer key presses, fewer mistakes, and a dictionary that learns the words he uses.

> Note: our project is a prototype of the keyboard's logic. It shows the suggestions in a list; in a real phone, the chosen word would be inserted into the message. The dictionary is English only (A–Z).

## How to build and run

Requirements: Windows, [MSYS2](https://www.msys2.org/) with the **UCRT64** environment, `g++`, and FLTK:

```
pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-fltk
```

In VS Code press **Ctrl+Shift+B** and choose **Build Console** or **Build GUI**. Or from a terminal:

```
g++ -std=c++17 -Wall main.cpp Trie.cpp Dictionary.cpp -o main.exe -static
g++ -std=c++17 -Wall gui.cpp Trie.cpp Dictionary.cpp -o t9_gui.exe -static -mwindows -lfltk -lole32 -luuid -lcomctl32 -lws2_32 -lwinspool -lgdi32 -lcomdlg32
```

Run `main.exe` or `t9_gui.exe` from the project folder, so the program finds `dictionary.txt`.

## Project structure

| File | Purpose |
|---|---|
| `Trie.h` / `Trie.cpp` | The Trie: insert, search, startsWith, autocomplete (DFS) and T9 prediction |
| `Dictionary.h` / `Dictionary.cpp` | Input helpers, loading and saving `dictionary.txt` |
| `main.cpp` | The console program |
| `gui.cpp` | The FLTK GUI program |
| `dictionary.txt` | The word list, one word per line |
| `.vscode/` | Build tasks and editor settings |

## Team

| Part | Code | Member |
|---|---|---|
| 1. Trie core | `Trie.h`, `Trie.cpp` (insert, search, startsWith, memory) | Ibrahim |
| 2. Autocomplete (DFS) | `Trie.cpp` (getSuggestions, collectWords) | Rady |
| 3. T9 prediction | `Trie.cpp` (KEYPAD, t9Search, t9Helper) | Sameh Sultan |
| 4. Dictionary and file | `Dictionary.h`, `Dictionary.cpp`, `dictionary.txt` | Mohamed Ahmed |
| 5. Console and build | `main.cpp`, `.vscode/` | Ahmed Fawzy |
| 6. GUI | `gui.cpp` | Ibrahim |
