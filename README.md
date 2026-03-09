# C++ Password Manager

A command line password manager

## Features
- Add, view, retrieve, and delete password entries
- XOR encrypted password storage
- Random password generation with customizable length and character options
- File persistence for saving/loading credentials between sessions

## Files
- `main.cpp` - Menu driven interface and user input handling
- `PasswordManager.h/.cpp` - Core logic for managing entries, encryption, and file I/O
- `PasswordEntry.h/.cpp` - Data class representing a single credential

## How to Run
```bash
g++ -o password_manager main.cpp PasswordManager.cpp PasswordEntry.cpp
./password_manager
```
