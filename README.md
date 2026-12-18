# C Contact Manager

A lightweight command-line contact management system written in C with persistent binary file storage.

## Features
- Add new contacts (Name, Phone, Email) with auto-incremented IDs
- List all saved contacts in a formatted table
- Search contacts by name
- Delete contacts by ID
- Persists data locally in `contacts.dat`

## Build & Run
```bash
gcc -Wall -Wextra -std=c11 main.c -o contact_manager
./contact_manager
