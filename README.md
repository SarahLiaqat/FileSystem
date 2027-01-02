# In-Memory File System

A console-based file system written in C++17. Folders are stored in memory and managed with typed commands, like a terminal. Data is cleared when the program closes.

Data Structures group project, Group 09, UET.

## Commands

| Command | What it does |
|---|---|
| `mkdir <name>` | Make a folder |
| `cd <path>` | Open a folder |
| `ls` | Show the contents of the current folder |
| `pwd` | Show the current path |
| `rm <path>` | Delete a folder and everything inside it |
| `mv <from> <to>` | Move a folder |
| `history` | Show past commands |
| `help` | Show the menu |
| `exit` | Quit |

Names cannot contain spaces.

## Data Structures

- **General tree:** each folder can have any number of children and keeps a pointer to its parent.
- **Hash map** (`unordered_map`): finds a child by name, O(1) on average.
- **Stack** (`stack`): stores the command history.

## Key Challenges

- **Path handling:** `resolve()` turns a path into a node in the tree.
- **Moving subtrees:** `mv` moves a folder to a new parent, so its contents move with it.
- **Command history:** every command is saved and can be listed with `history`.

## How to Run

```
g++ -std=c++17 main.cpp FileSystem.cpp path.cpp history.cpp remove_move.cpp -o fs
.\fs
```

## Example

```
mkdir docs
cd docs
pwd
cd ..
ls
```

## Files

| File | Contents |
|---|---|
| `Node.h` | Tree node |
| `FileSystem.h` | Class declaration |
| `FileSystem.cpp` | `mkdir`, `cd`, `ls`, `pwd` |
| `path.cpp` | Path handling |
| `history.cpp` | Command history |
| `remove_move.cpp` | `rm`, `mv` |
| `main.cpp` | Menu, commands and colored output |

## Team

| Member | Work |
|---|---|
| Sarah Liaqat (1273), Group Leader | Node structure, `mkdir`, `cd`, `ls`, `pwd`, menu, integration |
| Eman Fatima (1201) | Path handling, command history |
| Hadia (1213) | `rm`, `mv`, testing |
